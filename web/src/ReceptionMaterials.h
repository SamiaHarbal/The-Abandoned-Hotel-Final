#pragma once
#include "raylib.h"
#include <algorithm>
#include <cmath>

namespace hotel3d { namespace reception_materials {
inline float noise(int x, int y) {
    unsigned int h = static_cast<unsigned int>(x)*374761393u + static_cast<unsigned int>(y)*668265263u + 917u;
    h = (h ^ (h >> 13))*1274126177u;
    return (h & 65535)/65535.0f;
}
// Periodic smooth noise: the borders join, unlike the first block-based stains.
inline float smooth(float x, float y, int cell) {
    int ix = static_cast<int>(std::floor(x/cell)), iy = static_cast<int>(std::floor(y/cell));
    float fx = x/cell-ix, fy = y/cell-iy;
    fx = fx*fx*(3-2*fx); fy = fy*fy*(3-2*fy);
    int count = 512/cell;
    float a = noise((ix+count)%count, (iy+count)%count);
    float b = noise((ix+1+count)%count, (iy+count)%count);
    float d = noise((ix+count)%count, (iy+1+count)%count);
    float e = noise((ix+1+count)%count, (iy+1+count)%count);
    return (a+(b-a)*fx)*(1-fy)+(d+(e-d)*fx)*fy;
}
inline Color pixel(int m, int x, int y) {
    float fine = noise(x,y)-0.5f;
    float broad = smooth(static_cast<float>(x),static_cast<float>(y),64);
    float wear = smooth(static_cast<float>(x),static_cast<float>(y),16);
    float cloud = smooth(static_cast<float>(x),static_cast<float>(y),128);
    float r=0,g=0,b=0;
    if (m==0) {
        float grain = std::sin(x*0.39269908f + std::sin(y*0.02454369f)*2 + broad*5);
        float t = grain*12 + fine*15 + (broad-0.5f)*32;
        r=108+t; g=77+t; b=49+t;
        if (wear>0.76f && x%7<2) { r+=35; g+=30; b+=23; }
    } else if (m==1) {
        float pattern = std::sin(x*0.09817477f)*std::sin(y*0.09817477f);
        float t = pattern*8 + fine*10 + (broad-0.5f)*28;
        r=155+t; g=143+t; b=110+t;
        float peel = std::clamp((wear-0.60f)*5,0.0f,1.0f);
        r=r*(1-peel)+(120+fine*20)*peel;
        g=g*(1-peel)+(115+fine*20)*peel;
        b=b*(1-peel)+(97+fine*20)*peel;
        float damp = std::clamp((cloud-0.40f)*1.6f,0.0f,0.60f);
        r*=1-damp; g*=1-damp*0.88f; b*=1-damp*0.8f;
        float crack = std::abs(std::sin(x*0.02454369f + std::sin(y*0.04908738f)*0.7f));
        if (crack<0.018f && broad>0.38f) { r*=0.48f; g*=0.5f; b*=0.48f; }
    } else if (m==2) {
        bool dark = ((x/128+y/128)%2)==0;
        float t = (broad-0.5f)*30 + fine*14;
        r=(dark?69:135)+t; g=(dark?71:124)+t; b=(dark?65:100)+t;
        if (x%128<4 || y%128<4) { r=48+fine*9; g=45+fine*9; b=38+fine*9; }
        float dust = std::clamp((wear-0.48f)*0.8f,0.0f,0.32f);
        r=r*(1-dust)+126*dust; g=g*(1-dust)+113*dust; b=b*(1-dust)+88*dust;
        float tileWear=noise(x/128+41,y/128+19);
        float crack=std::abs((x%128)-(34+tileWear*55)-std::sin(y*0.09817477f)*13);
        if (crack<0.8f && broad>0.6f) { r*=0.56f; g*=0.56f; b*=0.56f; }
        float chip=std::abs((y%128)-noise(x/128+7,y/128+31)*106-12);
        if (x%128<10 && chip<3+wear*5) { r=66+fine*14; g=61+fine*14; b=49+fine*14; }
    } else if (m==3 || m==6) {
        float weave = (x%3==0?5.0f:0)+(y%3==0?4.0f:0);
        float t = fine*13 + (broad-0.5f)*34 + weave;
        r=(m==6?95:96)+t; g=(m==6?56:67)+t; b=(m==6?38:49)+t;
        float worn=std::clamp((wear-0.53f)*2.1f,0.0f,0.68f);
        r=r*(1-worn)+127*worn; g=g*(1-worn)+111*worn; b=b*(1-worn)+83*worn;
        if (m==6 && (x%128<5 || y%128<5)) { r+=13; g+=12; b+=8; }
        if (m==6) {
            float thread=std::clamp((broad-0.56f)*2.5f,0.0f,0.5f);
            r=r*(1-thread)+153*thread; g=g*(1-thread)+130*thread; b=b*(1-thread)+95*thread;
        }
        if (std::abs(std::sin(x*0.02454369f+y*0.09817477f))<0.045f && wear>0.65f) { r*=0.35f; g*=0.35f; b*=0.35f; }
    } else if (m==5) {
        float t = fine*15 + (broad-0.5f)*13;
        float combined=cloud*0.45f+broad*0.35f+wear*0.2f;
        float wet = std::clamp((combined-0.38f)*1.25f,0.0f,0.54f);
        float ring = std::abs(combined-0.51f)<0.016f?0.065f:0.0f;
        r=(137+t)*(1-wet-ring); g=(131+t)*(1-wet*0.93f-ring); b=(112+t)*(1-wet*0.88f-ring);
        if (wear>0.68f) { r+=14; g+=12; b+=10; }
    } else if (m==7) {
        float t = fine*11+(broad-0.5f)*30;
        r=182+t; g=164+t; b=121+t;
        if (y%32<2 && x>32 && x<470 && wear>0.28f) { r*=0.52f; g*=0.5f; b*=0.46f; }
    } else {
        float t = fine*12+(broad-0.5f)*28;
        r=178+t; g=166+t; b=137+t;
    }
    return Color{static_cast<unsigned char>(std::clamp(r,0.0f,255.0f)),
                 static_cast<unsigned char>(std::clamp(g,0.0f,255.0f)),
                 static_cast<unsigned char>(std::clamp(b,0.0f,255.0f)),255};
}
} }
