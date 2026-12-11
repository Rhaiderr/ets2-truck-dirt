// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
#include <d3d11.h>
#include <algorithm>
#include <cstdint>

namespace rain_upload {
// Resource addresses can be recycled by other plugins. Never trust the cache
// to describe an upload: validate the live D3D resource before reading data.
inline bool Describe(ID3D11Resource* resource, D3D11_TEXTURE2D_DESC* desc) {
    if (!resource) return false;
    D3D11_RESOURCE_DIMENSION dimension = D3D11_RESOURCE_DIMENSION_UNKNOWN;
    resource->GetType(&dimension);
    if (dimension != D3D11_RESOURCE_DIMENSION_TEXTURE2D) return false;
    static_cast<ID3D11Texture2D*>(resource)->GetDesc(desc);
    return desc->ArraySize == 1 && desc->SampleDesc.Count == 1;
}
inline bool Hash(const D3D11_TEXTURE2D_DESC& desc, UINT mip, const D3D11_BOX* box,
                 const void* data, UINT pitch, bool bc3, uint64_t* out) {
    if (!data || !out || mip >= desc.MipLevels || mip >= 32) return false;
    const UINT w = (std::max)(1u, desc.Width >> mip), h = (std::max)(1u, desc.Height >> mip);
    if (w < 16 || !h || w > D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION || h > D3D11_REQ_TEXTURE2D_U_OR_V_DIMENSION) return false;
    if (box && (box->left || box->top || box->front || box->right != w || box->bottom != h || box->back != 1)) return false;
    const UINT bytes = bc3 ? (w + 3) / 4 * 16 : w * 4;
    const UINT rows = bc3 ? (h + 3) / 4 : h;
    if (pitch < bytes) return false;
    uint64_t hash = 1469598103934665603ull;
    const auto* p = static_cast<const uint8_t*>(data);
    for (UINT row = 0; row < rows; ++row)
        for (UINT i = 0; i < bytes; ++i) {
            hash ^= p[size_t(row) * pitch + i];
            hash *= 1099511628211ull;
        }
    *out = hash;
    return true;
}
}
