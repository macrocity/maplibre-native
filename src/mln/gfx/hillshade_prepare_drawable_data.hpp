#pragma once

#include <mln/gfx/drawable_data.hpp>
#include <mln/util/tileset.hpp>

#include <memory>
#include <optional>

namespace mln {

namespace gfx {

class HillshadePrepareDrawableData : public DrawableData {
public:
    HillshadePrepareDrawableData(int32_t stride_,
                                 Tileset::RasterEncoding encoding_,
                                 uint8_t maxzoom_,
                                 std::optional<float> exaggerationZoom_ = std::nullopt)
        : stride(stride_),
          encoding(encoding_),
          maxzoom(maxzoom_),
          exaggerationZoom(exaggerationZoom_) {}

    int32_t stride;
    Tileset::RasterEncoding encoding;
    uint8_t maxzoom;
    /// The zoom the slope exaggeration is taken at (Source::setHillshadeExaggerationZoom); unset, the tile's own.
    std::optional<float> exaggerationZoom;
};

using UniqueHillshadePrepareDrawableData = std::unique_ptr<HillshadePrepareDrawableData>;

} // namespace gfx
} // namespace mln
