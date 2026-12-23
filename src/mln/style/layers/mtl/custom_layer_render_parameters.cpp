#include <mln/style/layers/mtl/custom_layer_render_parameters.hpp>
#include <mln/renderer/paint_parameters.hpp>
#include <mln/tile/tile_id.hpp>
#include <mln/gfx/texture2d.hpp>
#include <mln/renderer/render_terrain.hpp>
#include <mln/mtl/render_pass.hpp>
#include <mln/mtl/renderer_backend.hpp>
#include <mln/mtl/renderable_resource.hpp>
#include <mln/mtl/texture2d.hpp>

#include <Foundation/Foundation.hpp>
#include <Metal/Metal.hpp>

namespace mln {
namespace style {
namespace mtl {

CustomLayerRenderParameters::CustomLayerRenderParameters(const mln::PaintParameters& paintParameters)
    : mln::style::CustomLayerRenderParameters(paintParameters),
      renderPass(paintParameters.renderPass) {
    const mln::gfx::Renderable& renderable = paintParameters.backend.getDefaultRenderable();
    const mln::mtl::RenderableResource& resource = renderable.getResource<mln::mtl::RenderableResource>();
    if (const auto& buffer_ = resource.getCommandBuffer()) {
        commandBuffer = buffer_;
    }
    // The descriptor of the screen takes the frame's drawable, and waits when the GPU still holds them all. Before the
    // main pass (preRender) nothing is drawn to the screen yet, so the wait would only hold back the offscreen work.
    if (paintParameters.renderPass) {
        renderPassDesc = resource.getRenderPassDescriptor();
        const mln::mtl::RenderPass& metalRenderPass = static_cast<mln::mtl::RenderPass&>(*paintParameters.renderPass);
        encoder = metalRenderPass.getMetalEncoder();

        if (auto* terrain = paintParameters.terrain) {
            if (auto* depthTexture = terrain->getDrawnDepthTexture(paintParameters.context, renderable.getSize())) {
                terrainDepthTexture = static_cast<mln::mtl::Texture2D&>(*depthTexture).getMetalTexture();
            }
            if (paintParameters.deckDrapes) {
                for (const auto& [tile, texture] : *paintParameters.deckDrapes) {
                    if (auto* metal = static_cast<mln::mtl::Texture2D&>(*texture).getMetalTexture()) {
                        deckDrapes.push_back({tile.canonical.z,
                                              static_cast<int>(tile.canonical.x),
                                              static_cast<int>(tile.canonical.y),
                                              tile.wrap,
                                              metal});
                    }
                }
            }
        }
    }
}

} // namespace mtl
} // namespace style
} // namespace mln
