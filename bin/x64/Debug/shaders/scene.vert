#version 400 core
layout(location=0) in vec3 position;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 color;
layout(location=3) in vec2 uv;
layout(location=4) in float surface;
layout(location=5) in float part;
uniform mat4 vp, door, gate;
uniform bool shadow;
out vec3 P, N, tint;
out vec2 tex;
flat out int kind;
const vec3 sun = vec3(-0.65, 1.0, 0.55);
void main(){
    mat4 model = mat4(1.0);
    if(part == 1.0) model = door;
    if(part == 2.0) model = gate;
    P = (model * vec4(position,1)).xyz;
    N = mat3(model) * normal;
    tint = color;
    tex = uv;
    kind = int(surface);
    if(shadow){
        // Пересечение луча с плоскостью земли.
        P -= sun * (P.y / sun.y);
        P.y = 0.012;
    }
    gl_Position = vp * vec4(P,1);
}
