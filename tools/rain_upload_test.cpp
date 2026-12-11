#include <windows.h>
#include <d3d11.h>
#include "rain_upload.h"
#include <cstdio>
#include <cstring>
#define CHECK(x) do {if(!(x)){printf("FAIL line %d\n",__LINE__);return 1;}}while(0)
int main(){
 ID3D11Device* dev=nullptr;ID3D11DeviceContext* ctx=nullptr;
 CHECK(SUCCEEDED(D3D11CreateDevice(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,0,nullptr,0,D3D11_SDK_VERSION,&dev,nullptr,&ctx)));
 D3D11_BUFFER_DESC bd{};bd.ByteWidth=128;bd.Usage=D3D11_USAGE_DEFAULT;bd.BindFlags=D3D11_BIND_VERTEX_BUFFER;
 ID3D11Buffer* buffer=nullptr;CHECK(SUCCEEDED(dev->CreateBuffer(&bd,nullptr,&buffer)));
 SYSTEM_INFO info;GetSystemInfo(&info);auto* page=(unsigned char*)VirtualAlloc(nullptr,info.dwPageSize*2,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE);CHECK(page);
 DWORD old;CHECK(VirtualProtect(page+info.dwPageSize,info.dwPageSize,PAGE_NOACCESS,&old));
 auto* source=page+info.dwPageSize-128;memset(source,42,128);
 D3D11_TEXTURE2D_DESC desc{};CHECK(!rain_upload::Describe(buffer,&desc));
 // Same source is valid for the real upload, but not a cached 64x64 texture.
 ctx->UpdateSubresource(buffer,0,nullptr,source,256,0);
 desc.Width=64;desc.Height=64;desc.MipLevels=1;desc.ArraySize=1;desc.Format=DXGI_FORMAT_BC3_UNORM;desc.SampleDesc.Count=1;desc.Usage=D3D11_USAGE_DEFAULT;desc.BindFlags=D3D11_BIND_SHADER_RESOURCE;
 ID3D11Texture2D* tex=nullptr;CHECK(SUCCEEDED(dev->CreateTexture2D(&desc,nullptr,&tex)));CHECK(rain_upload::Describe(tex,&desc));
 uint64_t hash=0;CHECK(!rain_upload::Hash(desc,32,nullptr,source,256,true,&hash));CHECK(!rain_upload::Hash(desc,1,nullptr,source,256,true,&hash));
 D3D11_BOX partial{0,0,0,64,1,1};CHECK(!rain_upload::Hash(desc,0,&partial,source,256,true,&hash));CHECK(!rain_upload::Hash(desc,0,nullptr,source,127,true,&hash));
 memset(page,42,info.dwPageSize);CHECK(rain_upload::Hash(desc,0,nullptr,page,256,true,&hash));
 uint64_t expected=1469598103934665603ull;for(int i=0;i<4096;++i){expected^=42;expected*=1099511628211ull;}CHECK(hash==expected);
 tex->Release();buffer->Release();ctx->Release();dev->Release();VirtualFree(page,0,MEM_RELEASE);
 printf("PASS: live buffer rejected, guard page intact, mip/box/pitch validation, BC3 hash preserved\n");
}
