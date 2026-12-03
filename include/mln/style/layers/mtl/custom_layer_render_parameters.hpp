#pragma once

#include <mln/style/layers/custom_layer_render_parameters.hpp>
#include <mln/gfx/render_pass.hpp>
#include <mln/mtl/mtl_fwd.hpp>

#include <Foundation/Foundation.hpp>
#include <Metal/Metal.hpp>

#include <memory>
#include <vector>

namespace mln {

class PaintParameters;

namespace style {

namespace mtl {

/**
 * Metal subclass of CustomLayerRenderParameters
 */
struct CustomLayerRenderParameters : mln::style::CustomLayerRenderParameters {
    const std::unique_ptr<mln::gfx::RenderPass> &renderPass;
    mln::mtl::MTLRenderCommandEncoderPtr encoder;
    mln::mtl::MTLCommandBufferPtr commandBuffer;
    mln::mtl::MTLRenderPassDescriptorPtr renderPassDesc;
    /// The terrain depth pass's packed-RGBA output for this frame, or null when terrain is off or
    /// the pass has not drawn yet. Set only while drawing in the main render pass.
    MTL::Texture *terrainDepthTexture = nullptr;

    /// A drape tile's deck texture (terrain::isDeckLayer): the bridges' layers over tile z/x/y (x without the wrap,
    /// `wrap` worlds over), on nothing, tile-local like the ground's drape (north-west corner first).
    struct DeckDrape {
        int z, x, y, wrap;
        MTL::Texture *texture;
    };
    /// This frame's deck textures. Set only while drawing in the main render pass.
    std::vector<DeckDrape> deckDrapes;

    CustomLayerRenderParameters(const PaintParameters &);
};

} // namespace mtl
} // namespace style
} // namespace mln
