#pragma once

#include <mln/style/layers/custom_layer_render_parameters.hpp>

#include <cstdint>
#include <vector>

namespace mln {

class PaintParameters;

namespace style {
namespace gl {

/**
 * OpenGL subclass of CustomLayerRenderParameters. A custom layer that wants the terrain depth
 * texture casts the parameters it is given to this type, as Metal and Vulkan layers do to theirs.
 */
struct CustomLayerRenderParameters : mln::style::CustomLayerRenderParameters {
    /// Name of the terrain depth pass's packed-RGBA GL_TEXTURE_2D for this frame, or 0 when terrain is
    /// off or the pass has not drawn yet. Pixel size is the drawable's. Each pixel holds the mesh's
    /// window depth in [0, 1] packed as depth = r / 256^3 + g / 256^2 + b / 256 + a (decode with the
    /// engine's `unpack_depth`); uncovered pixels are white. It is sampled with nearest filtering
    /// and clamped edges.
    std::uint32_t terrainDepthTexture = 0;

    /// A drape tile's deck texture (terrain::isDeckLayer): the bridges' layers over tile z/x/y (x without the wrap,
    /// `wrap` worlds over), on nothing, premultiplied. As every OpenGL render target it has the tile's south-west
    /// corner first, where Metal's has the north-west one.
    struct DeckDrape {
        int z, x, y, wrap;
        /// Name of a mipmapped GL_TEXTURE_2D, and its side in pixels
        std::uint32_t texture, size;
    };
    /// This frame's deck textures. Set only while drawing in the main render pass.
    std::vector<DeckDrape> deckDrapes;

    explicit CustomLayerRenderParameters(const PaintParameters&);
};

} // namespace gl
} // namespace style
} // namespace mln
