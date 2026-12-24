#include <mln/style/layers/gl/custom_layer_render_parameters.hpp>
#include <mln/renderer/paint_parameters.hpp>
#include <mln/renderer/render_terrain.hpp>
#include <mln/gfx/renderer_backend.hpp>
#include <mln/gfx/renderable.hpp>
#include <mln/gl/texture2d.hpp>
#include <mln/tile/tile_id.hpp>

namespace mln {
namespace style {
namespace gl {

CustomLayerRenderParameters::CustomLayerRenderParameters(const mln::PaintParameters& paintParameters)
    : mln::style::CustomLayerRenderParameters(paintParameters) {
    if (auto* terrain = paintParameters.terrain) {
        if (auto* depthTexture = terrain->getDrawnDepthTexture(
                paintParameters.context, paintParameters.backend.getDefaultRenderable().getSize())) {
            terrainDepthTexture = static_cast<mln::gl::Texture2D&>(*depthTexture).getTextureID();
        }
        if (paintParameters.renderPass && paintParameters.deckDrapes) {
            for (const auto& [tile, texture] : *paintParameters.deckDrapes) {
                deckDrapes.push_back({tile.canonical.z,
                                      static_cast<int>(tile.canonical.x),
                                      static_cast<int>(tile.canonical.y),
                                      tile.wrap,
                                      static_cast<mln::gl::Texture2D&>(*texture).getTextureID(),
                                      texture->getSize().width});
            }
        }
    }
}

} // namespace gl
} // namespace style
} // namespace mln
