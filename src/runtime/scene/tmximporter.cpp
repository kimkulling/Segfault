#include "tmximporter.h"
#include "scene2d.h"

#include <iostream>

#include <pugixml.hpp>
#include <map>
#include <filesystem>
#include "stb_image.h"
#include "cppcore/IO/CsvReader.h"

namespace segfault::scene {
	
	struct Image {
		uint32_t width{ 0 };
		uint32_t height{ 0 };
		int32_t channels{ 0 };
		std::vector<uint8_t> data;
	};
    
	namespace {

        bool validateVersions(const std::string_view& mapVersion, const std::string_view& tiledVersion) {
            const std::string_view expMapVersion = "1.10";
            const std::string_view expTiledVersion = "1.11.2";
            return mapVersion == expMapVersion && tiledVersion == expTiledVersion;
        }

    	TmxRenderOrder getRenderOrder(const std::string_view& renderOrder) {
	        if (renderOrder == "right-down") {
		        return TmxRenderOrder::RightDown;
	        } else if (renderOrder == "right-up") {
		        return TmxRenderOrder::RightUp;
	        } else if (renderOrder == "left-down") {
		        return TmxRenderOrder::LeftDown;
	        } else if (renderOrder == "left-up") {
	        	return TmxRenderOrder::LeftUp;
	        }
        	return TmxRenderOrder::Invalid;
        }

    	bool parseTiles(const std::string &tiles, TmxMap *map, TmxLayer *layer) {
        	if (tiles.empty()) {
        		return false;
        	}

        	if (layer == nullptr) {
        		return false;
        	}

        	std::vector<std::vector<std::string>> tileDesc = cppcore::CsvReader::readFromMemory(tiles);
			if (tileDesc.empty()) {
				return false;
			}

        	for (const auto& tile : tileDesc) {
				for (const auto& tileId : tile) {
					if (tileId.empty()) {
						continue;
					}
					const int tileIdInt = std::stoi(tileId);
					if (tileIdInt >= map->tileSet->tilecount) {
						std::cerr << "Invalid tile id: " << tileIdInt << std::endl;
						return false;
					}
					layer->data.push_back(tileIdInt);
				}
        	}

	        return true;
        }
    }

	void separatePathAndFileName(const std::string_view& fullPath, std::string& path, std::string& fileName) {
		auto pos = fullPath.find_last_of("/\\");
		if (pos != std::string::npos) {
			path = fullPath.substr(0, pos);
			fileName = fullPath.substr(pos + 1);
		} else {
			path.clear();
			fileName = fullPath;
		}
	}

    TmxMap *TmxImporter::import(const Uri& mapName) {
		std::string mapPath, filename;
		separatePathAndFileName(mapName, mapPath, filename);
		FILE *file = fopen(mapName.c_str(), "rb");
		if (file == nullptr) {
			return nullptr;
		}
		std::filesystem::path path{mapName};
		size_t size = std::filesystem::file_size(path);
		if (size == 0) {
			return nullptr;
		}

		std::vector<char> buffer(size);
		size_t readSize = fread(buffer.data(),1, size, file);
		fclose(file);
		if (readSize != size) {
			return nullptr;
		}

		pugi::xml_document tiledDoc;
		pugi::xml_parse_result result = tiledDoc.load_buffer(buffer.data(), buffer.size());
		if (!result) {
			return nullptr;
		}
		pugi::xml_node mapNode = tiledDoc.child("map");
		const std::string mapVersion = mapNode.attribute("version").as_string();
		const std::string tiledVersion = mapNode.attribute("tiledversion").as_string();
		if (!validateVersions(mapVersion, tiledVersion)) {
			return nullptr;
		}

		const int width = mapNode.attribute("width").as_int();
		const int height = mapNode.attribute("height").as_int();
		const int tilewidth = mapNode.child("tileset").attribute("tilewidth").as_int();
		const int tileheight = mapNode.child("tileset").attribute("tileheight").as_int();

		pugi::xml_node tileset = mapNode.child("tileset");
		if (!tileset) {
			return nullptr;
		}

		std::string source = tileset.attribute("source").as_string();
		if (source.empty()) {
			return nullptr;
		}

		if (!mapPath.empty()) {
			source = mapPath + "/" + source;
		}
		path.assign(source);
		size = std::filesystem::file_size(path);
		if (size == 0) {
			return nullptr;
		}

		file = fopen(source.c_str(), "rb");
		if (file == nullptr) {
			return nullptr;
		}

		std::vector<char> tilesetBuffer(size);
		const size_t tilesetSize = fread(tilesetBuffer.data(), 1, size, file);
		if (tilesetSize != size) {
			return nullptr;
		}

		pugi::xml_document tilesetDoc;
		result = tilesetDoc.load_buffer(tilesetBuffer.data(), tilesetBuffer.size());
		if (!result) {
			return nullptr;
		}

		pugi::xml_node tsNode = tilesetDoc.child("tileset");
		if (!tsNode) {
			return nullptr;
		}

		std::string tileSetVersion = tsNode.attribute("version").as_string();
		std::string tileSetName = tsNode.attribute("name").as_string();

		int spacing = tsNode.attribute("spacing").as_int();
		int margin = tsNode.attribute("margin").as_int();
		int tilecount = tsNode.attribute("tilecount").as_int();
		int columns = tsNode.attribute("columns").as_int();
		pugi::xml_node imageNode = tsNode.child("image");
		if (!imageNode) {
			return nullptr;
		}
		std::string imageName = imageNode.attribute("source").as_string();
		if (imageName.empty()) {
			return nullptr;
		}

		if (!mapPath.empty()) {
			imageName = mapPath + "/" + imageName;
		}
		path.assign(imageName);
		size = std::filesystem::file_size(path);
		if (size == 0) {
			return nullptr;
		}

		Image* tilesetImage = new Image();
		if (tilesetImage == nullptr) {
			return nullptr;
		}

		auto *tileSet = new TileSet;
		tileSet->name = tileSetName;
		tileSet->tiles.push_back(tilesetImage);
		tileSet->spacing = spacing;
		tileSet->margin = margin;
		tileSet->tilecount = tilecount;
		tileSet->columns = columns;

    	auto *map = new TmxMap;
    	map->tileSet = tileSet;

    	auto layerNodes = mapNode.children("layer");
    	const size_t numLayers = std::distance(layerNodes.begin(), layerNodes.end());
		if (numLayers == 0) {
			return map;
		}

    	for (pugi::xml_node layerNode : mapNode.children("layer")) {
    		if (!layerNode) {
    			continue;
    		}
    		std::string renderOrder = layerNode.attribute("renderorder").as_string();
    		if (renderOrder.empty()) {
    			renderOrder = "right-down";
    		}
    		const TmxRenderOrder renderOrderEnum = getRenderOrder(renderOrder);
    		if (renderOrderEnum != TmxRenderOrder::RightDown) {
    			assert(false);
    		}

    		const int layerId = layerNode.attribute("id").as_int();
    		const std::string layerName = layerNode.attribute("name").as_string();
    		const int layerWidth = layerNode.attribute("width").as_int();
    		const int layerHeight = layerNode.attribute("height").as_int();

    		const pugi::xml_node dataNode = layerNode.child("data");
    		if (!dataNode) {
    			return nullptr;
    		}
    		
    		if (const std::string encoding = dataNode.attribute("encoding").as_string(); encoding != "csv") {
    			return nullptr;
    		}

    		std::string tiles = dataNode.text().get();
    		if (tiles.empty()) {
    			return nullptr;
    		}

    		auto *layer = new TmxLayer;
    		if (!parseTiles(tiles, map, layer)) {
				delete layer;
				return nullptr;
    		}

    		layer->id = layerId;
    		layer->name = layerName;
    		layer->width = layerWidth;
    		layer->height = layerHeight;
    		map->layers.push_back(layer);
    	}

		return map;
    }
} // namespace segfault::scene
