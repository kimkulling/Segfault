//
// Created by kimku on 18.09.2026.
//

#pragma once
#include <string>
#include <vector>

namespace segfault::scene {
    
    struct Image;
    struct Map;

    class Layer;

    enum class TmxRenderOrder {
        Invalid = -1,
        RightDown,
        RightUp,
        LeftDown,
        LeftUp,
        Count
    };

    struct TileSet {
        std::string name;
        int spacing{ -1 };
        int margin{ -1 };
        int tilecount{ -1 };
        int columns{ -1 };
        std::vector<Image*> tiles;
    };

    using Uri = std::string;

    class TmxImporter final {
    public:
        TmxImporter() = default;
        ~TmxImporter() = default;
        Map *import(const Uri& mapName);
    };

} // namespace segfault::scene
