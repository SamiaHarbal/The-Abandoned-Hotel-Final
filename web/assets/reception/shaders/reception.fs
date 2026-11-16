#version 100
precision highp float;
precision highp int;
varying vec3 world;
varying vec3 normal;
varying vec2 uv;
varying vec4 color;
uniform sampler2D texture0;
uniform vec4 colDiffuse;
uniform vec3 eye;
uniform float readable;
uniform int surfaceKind;

// Fixed visual shadow proxies; these never participate in gameplay collisions.
bool blocked(vec3 origin, vec3 delta, vec3 lo, vec3 hi) {
    vec3 safeDelta=vec3(abs(delta.x)<0.00001?0.00001:delta.x, abs(delta.y)<0.00001?0.00001:delta.y, abs(delta.z)<0.00001?0.00001:delta.z);
    vec3 a=(lo-origin)/safeDelta, b=(hi-origin)/safeDelta;
    vec3 nearT=min(a,b), farT=max(a,b);
    float first=max(max(nearT.x,nearT.y),nearT.z);
    float last=min(min(farT.x,farT.y),farT.z);
    return last>max(first,0.005) && first<0.985;
}
float visibility(vec3 lamp) {
    vec3 origin=world+normalize(normal)*0.016, delta=lamp-origin;
    bool hit=blocked(origin,delta,vec3(-4.5,0.11,-1.7),vec3(0.5,1.41,-0.4));
    hit=hit || blocked(origin,delta,vec3(-5.36,0.96,1.36),vec3(-4.04,1.07,2.44));
    hit=hit || blocked(origin,delta,vec3(4.04,0.94,0.96),vec3(5.36,1.05,2.04));
    hit=hit || blocked(origin,delta,vec3(-5.16,1.04,-4.14),vec3(-3.84,1.15,-3.06));
    hit=hit || blocked(origin,delta,vec3(3.84,1.02,-5.34),vec3(5.16,1.13,-4.26));
    hit=hit || blocked(origin,delta,vec3(-0.66,1.02,-3.34),vec3(0.66,1.13,-2.26));
    hit=hit || blocked(origin,delta,vec3(-0.66,0.98,-5.04),vec3(0.66,1.09,-3.96));
    hit=hit || blocked(origin,delta,vec3(4.44,0.89,3.91),vec3(5.76,1.0,4.99));
    return hit?0.16:1.0;
}
vec3 light(vec3 p, vec3 hue, float power) {
    vec3 d=p-world; float r=length(d);
    float diffuse=0.06+0.94*max(dot(normalize(normal),normalize(d)),0.0);
    return hue*power*diffuse*visibility(p)/(1.0+0.44*r*r);
}
// Large world-space variation breaks the repeated 512px stains without extra assets.
float hash2(vec2 p) {
    return fract(sin(dot(p,vec2(127.1,311.7)))*43758.5453);
}
float grime(vec2 p) {
    vec2 cell=floor(p), f=fract(p);
    f=f*f*(3.0-2.0*f);
    return mix(mix(hash2(cell),hash2(cell+vec2(1,0)),f.x),
               mix(hash2(cell+vec2(0,1)),hash2(cell+vec2(1,1)),f.x),f.y);
}
vec3 weathered(vec3 tex,vec3 weights) {
    vec3 albedo=tex*colDiffuse.rgb*color.rgb;
    if(readable>0.5) return albedo;
    float mottling=grime(world.xz*0.57+vec2(19.3,7.8));
    if(surfaceKind==5) {
        vec3 alternate=texture2D(texture0,world.zy*0.193+vec2(0.37,0.61)).rgb*weights.x
                      +texture2D(texture0,world.xz*0.193+vec2(0.37,0.61)).rgb*weights.y
                      +texture2D(texture0,world.xy*0.193+vec2(0.37,0.61)).rgb*weights.z;
        albedo=mix(tex,alternate,0.58)*colDiffuse.rgb*color.rgb;
        float water=grime(world.xz*0.21+vec2(4.7,11.1));
        albedo*=0.77+0.30*water;
    } else if(surfaceKind==1) {
        float horizontal=abs(world.x)>6.7?world.z:world.x;
        float streak=grime(vec2(horizontal*1.3,world.y*0.12)+vec2(21.4,3.6));
        albedo*=0.78+0.28*streak;
    } else if(surfaceKind==2) {
        float edge=max(smoothstep(5.2,6.9,abs(world.x)),smoothstep(6.3,7.9,abs(world.z)));
        float dust=(0.08+0.28*edge)*(0.35+0.65*mottling);
        albedo=mix(albedo,vec3(0.31,0.265,0.19),dust);
        float stain=smoothstep(0.58,0.82,grime(world.xz*0.41+vec2(2.1,31.7)));
        albedo*=1.0-0.28*stain;
    } else if(surfaceKind==6) {
        float traffic=exp(-world.x*world.x*3.4)*(0.45+0.55*mottling);
        albedo=mix(albedo,vec3(0.31,0.235,0.15),traffic*0.32);
        albedo*=0.79+0.25*mottling;
    } else if(surfaceKind==0 && normal.y>0.75) {
        albedo=mix(albedo,vec3(0.24,0.205,0.15),0.10+0.12*mottling);
    } else if(surfaceKind==7) {
        albedo=mix(albedo,vec3(0.35,0.29,0.19),mottling*0.18);
    }
    return albedo;
}
void main() {
    vec3 n=pow(abs(normalize(normal)),vec3(8.0)); n/=max(n.x+n.y+n.z,0.001);
    vec3 tex=texture2D(texture0,world.zy*0.7).rgb*n.x
            +texture2D(texture0,world.xz*0.7).rgb*n.y
            +texture2D(texture0,world.xy*0.7).rgb*n.z;
    vec3 illumination=vec3(0.18,0.195,0.22);
    illumination+=light(vec3(-2.0,2.23,-1.05),vec3(1.0,0.66,0.29),3.4);
    illumination+=light(vec3(-5.8,2.5,2.0),vec3(1.0,0.66,0.31),3.0);
    illumination+=light(vec3(5.8,2.5,-4.5),vec3(1.0,0.66,0.31),3.1);
    illumination+=light(vec3(0.0,3.1,4.8),vec3(0.36,0.48,0.67),0.38);
    illumination+=light(vec3(0.0,2.8,-6.8),vec3(0.53,0.59,0.69),0.65);
    illumination=max(illumination,vec3(0.70,0.63,0.47)*readable);
    float wallDamp=1.0;
    if(abs(normal.y)<0.2 && (abs(world.x)>6.7 || abs(world.z)>7.6)) {
        float wave=0.5+0.5*sin(world.x*1.7+world.z*1.1+sin(world.z*3.0));
        wallDamp=1.0-(0.30+wave*0.20)*(1.0-smoothstep(0.9,2.15,world.y));
    }
    vec3 base=weathered(tex,n)*illumination*wallDamp;
    float fog=clamp((length(eye-world)-9.0)*0.004,0.0,0.03);
    gl_FragColor=vec4(mix(base,vec3(0.018,0.023,0.029),fog),colDiffuse.a*color.a);
}
