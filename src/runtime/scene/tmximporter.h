//
// Created by kimku on 18.09.2026.
//

#pragma once

#include <string>
#include <vector>
#include <map>

namespace segfault::scene {
    
    struct Image;
    
    using TileLookup = std::map<std::string, size_t>;

    struct TileSet {
        std::string name;
        int spacing{ -1 };
        int margin{ -1 };
        int tilecount{ -1 };
        int columns{ -1 };
        std::vector<Image*> tiles;
    };

    struct TmxLayer {
        std::string name;
        int id{ -1 };
        int width{ -1 };
        int height{ -1 };
        std::vector<int32_t> data{};
    };

    struct TmxMap {
        TileSet* tileSet{ nullptr };
        TileLookup tileLookup{};
        int32_t width{ 0 };
        int32_t height{ 0 };
        std::vector<TmxLayer*> layers{};
    };

    enum class TmxRenderOrder {
        Invalid = -1,
        RightDown,
        RightUp,
        LeftDown,
        LeftUp,
        Count
    };

    using Uri = std::string;

    class TmxImporter final {
    public:
        TmxImporter() = default;
        ~TmxImporter() = default;
        TmxMap *import(const Uri& mapName);
    };

} // namespace segfault::scene
