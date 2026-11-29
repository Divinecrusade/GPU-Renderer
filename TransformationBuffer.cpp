#include "TransformationBuffer.hpp"

namespace gpu_renderer::bindable {

std::unique_ptr<VertexConstBuffer<DirectX::XMMATRIX>>
    TransformationBuffer::vertex_const_buffer_{nullptr};

TransformationBuffer::TransformationBuffer(Graphics& gfx, Drawable& parent)
    :
parent_{parent} {
  if (!vertex_const_buffer_) {
    vertex_const_buffer_ =
        std::make_unique<VertexConstBuffer<DirectX::XMMATRIX>>(gfx);
  }
}

void TransformationBuffer::Bind(Graphics& gfx)
{
  vertex_const_buffer_->Update(gfx, DirectX::XMMatrixTranspose(parent_.GetTransformation() * gfx.GetProjection()));
  vertex_const_buffer_->Bind(gfx);
}
}