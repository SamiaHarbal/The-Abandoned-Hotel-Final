#include "ReceptionDecor.h"
#include "raymath.h"
#include "ReceptionMaterials.h"
#include <cmath>
#include <algorithm>
#include <string>
namespace hotel3d {
namespace {
Vector3 v(float x,float y,float z) { return {x,y,z}; }
Color c(int r,int g,int b) { return {static_cast<unsigned char>(r),static_cast<unsigned char>(g),static_cast<unsigned char>(b),255}; }
float noise(int x,int y) { unsigned int h = static_cast<unsigned int>(x)*374761393u+static_cast<unsigned int>(y)*668265263u+917u; h=(h^(h>>13))*1274126177u; return (h&65535)/65535.0f; }
std::string asset(const char* name) {
    std::string relative=std::string("assets/reception/shaders/")+name;
    if (FileExists(relative.c_str())) return relative;
    return std::string(GetApplicationDirectory())+relative;
}
}
void ReceptionDecor::load() {
    if (cube_.meshCount || !IsWindowReady()) return;
    // Deterministic original materials, no external images or licensing dependency.
    for(int m=0;m<8;++m) {
        Image im=GenImageColor(512,512,WHITE);
        auto* pixels=static_cast<Color*>(im.data);
        for(int y=0;y<512;++y) for(int x=0;x<512;++x)
            pixels[y*512+x]=reception_materials::pixel(m,x,y);
        textures_[m]=LoadTextureFromImage(im);
        GenTextureMipmaps(&textures_[m]);
        SetTextureFilter(textures_[m],TEXTURE_FILTER_TRILINEAR);
        SetTextureWrap(textures_[m],TEXTURE_WRAP_REPEAT);
        UnloadImage(im);
    }
    cube_=LoadModelFromMesh(GenMeshCube(1,1,1));
    shader_=LoadShader(asset("reception.vs").c_str(),asset("reception.fs").c_str());
    if (!IsShaderValid(shader_)) { TraceLog(LOG_ERROR, "Reception shader unavailable"); release(); return; }
    shader_.locs[SHADER_LOC_MATRIX_MODEL]=GetShaderLocation(shader_,"matModel");
    shader_.locs[SHADER_LOC_MATRIX_NORMAL]=GetShaderLocation(shader_,"matNormal");
    eyeLocation_=GetShaderLocation(shader_,"eye");
    readableLocation_=GetShaderLocation(shader_,"readable");
    materialLocation_=GetShaderLocation(shader_,"surfaceKind");
    cube_.materials[0].shader=shader_;
}
void ReceptionDecor::release() {
    if (!cube_.meshCount) return;
    // Model owns mesh/material arrays; textures and custom shader are owned here.
    UnloadModel(cube_); cube_={};
    for(auto& t:textures_) { UnloadTexture(t); t={}; }
    UnloadShader(shader_); shader_={};
}
void ReceptionDecor::box(Vector3 p,Vector3 s,int m,Color tint) const {
    if (!cube_.meshCount) return;
    SetShaderValue(shader_,materialLocation_,&m,SHADER_UNIFORM_INT);
    cube_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=textures_[m];
    DrawModelEx(cube_,p,v(0,1,0),0,s,tint);
}
void ReceptionDecor::table(float x,float z,float top) const {
    box(v(x,top-0.055f,z),v(1.32f,0.11f,1.08f),0,c(164,139,110));
    box(v(x,top-0.22f,z),v(1.12f,0.24f,0.88f),0,c(103,89,72));
    for(int a:{-1,1}) for(int b:{-1,1})
        box(v(x+a*0.48f,(top-0.28f)/2,z+b*0.36f),v(0.09f,top-0.28f,0.09f),0,c(98,80,61));
    box(v(x,top-0.20f,z+0.45f),v(0.19f,0.035f,0.035f),4,c(165,129,57));
}
void ReceptionDecor::chair(float x,float z,float angle) const {
    // Local points rotated so both armchairs face the lobby.
    auto part=[&](float a,float b,float d,Vector3 s,int m,Color tint) {
        Vector3 p=v(x+a*std::cos(angle)+d*std::sin(angle),b,z-a*std::sin(angle)+d*std::cos(angle));
        if (!cube_.meshCount) return;
        SetShaderValue(shader_,materialLocation_,&m,SHADER_UNIFORM_INT);
        cube_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=textures_[m];
        DrawModelEx(cube_,p,v(0,1,0),angle*RAD2DEG,s,tint);
    };
    for(int a:{-1,1}) for(int b:{-1,1}) part(a*0.52f,0.22f,b*0.48f,v(0.10f,0.44f,0.10f),0,c(83,65,48));
    part(0,0.48f,0,v(1.30f,0.22f,1.25f),0,c(111,82,53));
    part(0,0.67f,0,v(1.05f,0.22f,1.05f),3,c(186,167,143));
    part(0,1.08f,0.52f,v(1.27f,1.08f,0.24f),0,c(91,69,48));
    part(0,1.10f,0.36f,v(1.07f,0.87f,0.17f),3,c(186,167,143));
    for(int a:{-1,1}) {
        part(a*0.61f,0.87f,0,v(0.18f,0.48f,1.18f),3,c(168,150,129));
        part(a*0.61f,1.12f,0,v(0.21f,0.09f,1.20f),0,c(125,95,59));
    }
}
void ReceptionDecor::lamp(float x,float y,float z) const {
    box(v(x,y-0.42f,z),v(0.07f,0.75f,0.07f),4,c(155,115,48));
    DrawCylinder(v(x,y,z),0.22f,0.38f,0.38f,24,c(191,154,94));
    DrawSphere(v(x,y-0.17f,z),0.12f,c(255,221,151));
    box(v(x,y-0.80f,z),v(0.32f,0.06f,0.28f),0,c(97,77,54));
}
void ReceptionDecor::picture(float x,float z,float angle) const {
    if (!cube_.meshCount) return;
    float side=x<0?-1.0f:1.0f;
    auto part=[&](float depth,float y,float dz,Vector3 size,int m,Color tint) {
        Vector3 p=v(x-side*depth,2.05f+y*std::cos(angle)-dz*std::sin(angle),
                    z+y*std::sin(angle)+dz*std::cos(angle));
        SetShaderValue(shader_,materialLocation_,&m,SHADER_UNIFORM_INT);
        cube_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=textures_[m];
        DrawModelEx(cube_,p,v(1,0,0),angle*RAD2DEG,size,tint);
    };
    part(0,0,0,v(0.13f,1.07f,1.65f),0,c(106,82,51));
    part(0.08f,0,0,v(0.025f,0.88f,1.45f),4,c(150,139,106));
    part(0.10f,-0.22f,0,v(0.028f,0.29f,1.30f),1,c(54,75,72));
    for(int i=0;i<9;++i)
        part(0.12f,-0.06f+std::sin(i*1.4f)*0.09f,-0.56f+i*0.14f,
             v(0.025f,0.12f,0.14f),1,c(71,87,78));
}
void ReceptionDecor::paper(float x,float y,float z,float angle) const {
    if (!cube_.meshCount) return;
    int material=7;
    SetShaderValue(shader_,materialLocation_,&material,SHADER_UNIFORM_INT);
    cube_.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture=textures_[material];
    DrawModelEx(cube_,v(x,y,z),v(0,1,0),angle*RAD2DEG,v(0.30f,0.004f,0.40f),c(193,179,140));
}
void ReceptionDecor::accessories() const {
    // Black rotary telephone: base, dial, cradle and curved-looking receiver.
    box(v(-0.85f,1.47f,-1.05f),v(0.55f,0.12f,0.42f),0,c(35,36,32));
    DrawCylinder(v(-0.85f,1.535f,-0.96f),0.125f,0.125f,0.018f,32,c(116,98,62));
    DrawCylinder(v(-0.85f,1.555f,-0.96f),0.067f,0.067f,0.012f,24,c(35,36,32));
    for(int i=0;i<10;++i) {
        float a=i*0.6283185f;
        DrawSphere(v(-0.85f+std::cos(a)*0.094f,1.562f,-0.96f+std::sin(a)*0.094f),0.018f,c(26,25,22));
    }
    for(int s:{-1,1}) {
        box(v(-0.85f+s*0.19f,1.61f,-1.18f),v(0.055f,0.20f,0.06f),0,c(48,46,38));
        DrawSphere(v(-0.85f+s*0.23f,1.72f,-1.18f),0.083f,c(28,29,26));
    }
    box(v(-0.85f,1.74f,-1.18f),v(0.43f,0.075f,0.09f),0,c(35,36,32));
    for(int i=0;i<20;++i)
        DrawSphere(v(-0.47f+std::sin(i*1.9f)*0.025f,1.43f,-1.14f+i*0.022f),0.015f,c(31,29,24));
    // Tarnished service bell and loose hotel stationery.
    DrawCylinder(v(-2.65f,1.425f,-0.75f),0.14f,0.16f,0.045f,32,c(77,68,45));
    DrawSphere(v(-2.65f,1.46f,-0.75f),0.11f,c(158,127,63));
    DrawCylinder(v(-2.65f,1.56f,-0.75f),0.028f,0.025f,0.04f,16,c(168,137,74));
    for(int i=0;i<5;++i)
        box(v(-4.10f+i*0.055f,1.418f+i*0.003f,-1.12f+i*0.035f),v(0.30f,0.004f,0.40f),7,c(207,193,153));
    paper(-3.72f,1.416f,-0.63f,-0.19f);
    paper(-1.43f,1.416f,-0.64f,0.13f);
    paper(-1.18f,1.421f,-0.70f,-0.08f);
    // Dust on the receiver, chipped Bakelite corners, pen and register spine.
    box(v(-0.86f,1.780f,-1.18f),v(0.27f,0.006f,0.052f),4,c(89,80,61));
    box(v(-1.105f,1.502f,-0.88f),v(0.025f,0.015f,0.07f),4,c(103,91,66));
    box(v(-3.60f,1.503f,-1.05f),v(0.018f,0.016f,0.38f),0,c(67,58,40));
    box(v(-3.24f,1.512f,-0.97f),v(0.32f,0.018f,0.018f),0,c(54,49,33));
    box(v(-3.42f,1.511f,-0.97f),v(0.04f,0.018f,0.02f),4,c(121,100,58));
    // Small residue beneath the bell and curled stationery corners.
    box(v(-2.73f,1.415f,-0.76f),v(0.37f,0.005f,0.27f),0,c(91,77,50));
    box(v(-3.86f,1.427f,-0.80f),v(0.055f,0.019f,0.045f),7,c(172,157,119));
    // Damaged wall plaster and hanging wallpaper edges: thin layers, no new collision.
    for(int s:{-1,1}) {
        for(int i=0;i<6;++i) {
            float z=-6.8f+i*2.45f+(noise(i,s+8)-0.5f)*0.46f;
            box(v(s*6.955f,1.55f+noise(i,3)*0.55f,z),v(0.012f,0.36f+noise(i,4)*0.4f,0.16f),5,c(168,157,129));
            box(v(s*6.934f,1.32f+noise(i,3)*0.55f,z+0.06f),v(0.038f,0.16f,0.14f),1,c(113,104,79));
        }
    }
    // Cracked patches on chair cushions, exposed pale stuffing.
    for(int s:{-1,1})
        box(v(s<0?-5.32f:5.06f,0.786f,s<0?3.72f:2.77f),v(0.20f,0.012f,0.085f),4,c(137,126,98));
    // Irregular accumulated plaster and grit against the skirting, away from pickups.
    for(int i=0;i<26;++i) {
        float x=i%2==0?-6.57f:6.62f;
        float z=-6.7f+noise(i,117)*13.4f;
        box(v(x+noise(i,16)*0.15f,0.13f,z),v(0.10f+noise(i,12)*0.13f,0.025f,0.055f+noise(i,22)*0.08f),5,c(151,139,106));
    }
    // Floor grit, small plaster chips and frayed carpet edges.
    for(int i=0;i<40;++i) {
        float x=(noise(i,23)-0.5f)*12.5f, z=(noise(i,31)-0.5f)*14;
        box(v(x,0.125f,z),v(0.025f+noise(i,1)*0.045f,0.024f,0.04f),5,c(154,142,112));
    }
    for(int i=0;i<22;++i) {
        float z=1.15f+i*0.17f;
        box(v(-1.71f-noise(i,7)*0.045f,0.122f,z),v(0.08f,0.008f,0.012f),6,c(166,145,112));
        box(v(1.71f+noise(i,5)*0.045f,0.122f,z),v(0.08f,0.008f,0.012f),6,c(166,145,112));
    }
    // A dim, aged ceiling pendant: cage, chain and warm bulb.
    box(v(0,3.05f,3.8f),v(0.025f,0.40f,0.025f),0,c(62,56,42));
    DrawCylinder(v(0,2.78f,3.8f),0.32f,0.40f,0.12f,24,c(81,71,49));
    DrawSphere(v(0,2.75f,3.8f),0.10f,c(178,139,73));
    for(int s:{-1,1}) box(v(s*0.27f,2.69f,3.8f),v(0.025f,0.23f,0.025f),0,c(74,66,45));
}
void ReceptionDecor::draw(Vector3 eye) const {
    if (!cube_.meshCount) return;
    SetShaderValue(shader_,eyeLocation_,&eye,SHADER_UNIFORM_VEC3);
    box(v(0,0.05f,0),v(14,0.12f,16),2,WHITE);
    box(v(0,3.4f,0),v(14,0.18f,16),5,c(176,169,150));
    for(int side:{-1,1}) {
        box(v(side*7.05f,1.7f,0),v(0.15f,3.4f,16),1,c(222,213,184));
        box(v(0,1.7f,side*8.05f),v(14,3.4f,0.15f),1,c(222,213,184));
        box(v(side*6.94f,0.52f,0),v(0.08f,0.86f,16),0,c(104,104,85));
        box(v(side*6.88f,1.0f,0),v(0.12f,0.09f,16),0,c(152,132,98));
        box(v(0,0.52f,side*7.94f),v(14,0.86f,0.08f),0,c(104,104,85));
        box(v(0,1.0f,side*7.88f),v(14,0.09f,0.12f),0,c(152,132,98));
        box(v(side*6.87f,3.18f,0),v(0.20f,0.18f,16),4,c(159,151,122));
        box(v(0,3.18f,side*7.87f),v(14,0.18f,0.20f),4,c(159,151,122));
        for(int i=-7;i<=7;++i) box(v(side*6.86f,0.53f,static_cast<float>(i)),v(0.05f,0.80f,0.045f),0,c(79,75,59));
    }
    // Original counter footprint, now panelled with a stone cap and brass trims.
    box(v(-2,0.65f,-1.05f),v(5,1.28f,1.3f),0,c(133,100,67));
    box(v(-2,1.34f,-1.05f),v(5.3f,0.14f,1.55f),4,c(108,113,103));
    box(v(-2,0.19f,-0.36f),v(5.08f,0.18f,0.09f),0,c(83,65,47));
    for(int i=0;i<5;++i) {
        float x=-4.0f+i;
        box(v(x,0.72f,-0.386f),v(0.84f,0.77f,0.045f),0,c(100,78,52));
        for(int s:{-1,1}) box(v(x+s*0.43f,0.72f,-0.35f),v(0.035f,0.87f,0.045f),4,c(149,116,59));
    }
    lamp(-2,2.23f,-1.05f);
    // Separate supports: top stays below each fixed interactive object's bottom.
    table(-4.7f,1.9f,1.07f); table(4.7f,1.5f,1.05f);
    table(-4.5f,-3.6f,1.15f); table(4.5f,-4.8f,1.13f);
    table(0,-2.8f,1.13f); table(0,-4.5f,1.09f);
    table(5.1f,4.45f,1.0f);
    chair(-5.38f,3.82f,-0.23f); chair(5.16f,2.86f,0.64f);
    // Door and jambs preserve the existing exit and its interaction point.
    box(v(0,1.35f,-7.87f),v(1.9f,2.65f,0.13f),0,c(135,106,74));
    for(int s:{-1,1}) box(v(s*1.02f,1.38f,-7.72f),v(0.16f,2.8f,0.23f),0,c(85,75,58));
    box(v(0,2.79f,-7.72f),v(2.2f,0.17f,0.23f),0,c(113,97,69));
    for(float y:{0.75f,1.95f}) box(v(0,y,-7.77f),v(1.48f,0.9f,0.06f),0,c(108,83,58));
    DrawSphere(v(0.68f,1.3f,-7.65f),0.08f,c(194,153,73));
    // Framed original abstract landscapes, recesses and wall-mounted lamps.
    for(int s:{-1,1}) {
        float x=s*6.83f;
        picture(x,s<0?-3.22f:-2.94f,s<0?-0.083f:0.035f);
        picture(x,s<0?1.54f:1.89f,s<0?0.025f:-0.062f);
        lamp(s*5.8f,2.5f,s<0?2.0f:-4.5f);
    }
    // Key rack behind reception, numbered slots suggested by brass plates.
    box(v(-3.5f,2.0f,-7.8f),v(2.3f,1.3f,0.20f),0,c(94,75,49));
    for(int row=0;row<3;++row) for(int col=0;col<6;++col) {
        box(v(-4.42f+col*0.36f,1.56f+row*0.39f,-7.66f),v(0.29f,0.30f,0.05f),0,c(43,42,35));
        box(v(-4.42f+col*0.36f,1.64f+row*0.39f,-7.62f),v(0.14f,0.045f,0.02f),4,c(165,136,73));
    }
    // Clock, ceiling beams, old carpet and scattered paper confined to floor level.
    DrawCylinderEx(v(3.3f,2.55f,-7.87f),v(3.3f,2.55f,-7.70f),0.39f,0.39f,40,c(121,92,54));
    DrawCylinderEx(v(3.3f,2.55f,-7.69f),v(3.3f,2.55f,-7.67f),0.33f,0.33f,40,c(194,183,147));
    box(v(3.3f,2.66f,-7.64f),v(0.025f,0.23f,0.02f),0,c(35,37,33));
    box(v(3.41f,2.55f,-7.64f),v(0.23f,0.025f,0.02f),0,c(35,37,33));
    box(v(0,0.122f,3.0f),v(3.4f,0.018f,3.9f),6,c(215,198,167));
    for(int s:{-1,1}) box(v(s*1.56f,0.134f,3),v(0.08f,0.008f,3.8f),4,c(147,118,65));
    for(float z:{-5.5f,0.0f,5.5f}) box(v(0,3.22f,z),v(14,0.16f,0.18f),0,c(86,81,63));
    for(int i=0;i<22;++i) {
        float x=(noise(i,8)-0.5f)*12, z=(noise(i,12)-0.5f)*13;
        box(v(x,0.128f,z),v(0.13f+noise(i,4)*0.17f,0.008f,0.22f),7,c(177,166,137));
    }
    accessories();
    // Guest register and a closed suitcase, purely decorative.
    box(v(-3.3f,1.45f,-1.05f),v(0.65f,0.07f,0.44f),3,c(102,105,79));
    box(v(-3.3f,1.49f,-1.05f),v(0.59f,0.015f,0.39f),7,c(219,203,165));
    box(v(5.9f,0.34f,5.7f),v(1.03f,0.43f,0.67f),3,c(110,100,74));
    for(int s:{-1,1}) box(v(5.9f+s*0.33f,0.34f,6.05f),v(0.07f,0.44f,0.035f),0,c(70,64,47));
}
void ReceptionDecor::drawObject(Vector3 p,int kind,bool selected) const {
    if (!cube_.meshCount) return;
    float readable=1.0f;
    SetShaderValue(shader_,readableLocation_,&readable,SHADER_UNIFORM_FLOAT);
    if(kind==0) {
        box(p,v(0.36f,0.10f,0.32f),0,c(235,196,99));
        DrawSphere(v(p.x+0.20f,p.y,p.z),0.09f,c(219,179,82));
        box(v(p.x,p.y,p.z-0.19f),v(0.13f,0.10f,0.10f),0,c(235,196,99));
    } else if(kind==1) {
        DrawCylinderEx(v(p.x-0.19f,p.y,p.z),v(p.x+0.13f,p.y,p.z),0.027f,0.027f,12,c(228,190,88));
        DrawSphereWires(v(p.x-0.23f,p.y,p.z),0.10f,8,12,c(240,205,113));
        box(v(p.x+0.10f,p.y,p.z+0.055f),v(0.12f,0.045f,0.10f),4,c(222,179,72));
    } else {
        box(v(p.x,p.y-0.15f,p.z),v(0.53f,0.28f,0.32f),0,c(79,94,86));
        box(v(p.x,p.y+0.005f,p.z),v(0.47f,0.025f,0.28f),4,c(219,211,169));
        for(int i=0;i<4;++i) box(v(p.x,p.y+0.022f,p.z-0.08f+i*0.045f),v(0.33f,0.005f,0.008f),0,c(68,72,61));
    }
    readable=0.0f;
    SetShaderValue(shader_,readableLocation_,&readable,SHADER_UNIFORM_FLOAT);
    if(selected) DrawCubeWires(p,0.92f,1.0f,0.92f,c(240,222,141));
}
}
