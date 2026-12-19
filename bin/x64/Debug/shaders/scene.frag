#version 400 core
in vec3 P, N, tint;
in vec2 tex;
flat in int kind;
uniform sampler2DArray maps;
uniform vec3 eye, lamp;
uniform bool shadow, night;
out vec4 fragColor;
const vec3 sun = vec3(-0.65, 1.0, 0.55);
void main(){
    if(shadow){
        fragColor = vec4(.12,.10,.19,.35);
        return;
    }
    vec3 base = tint;
    if(kind < 5) base *= texture(maps,vec3(tex,float(kind))).rgb;
    if(kind == 4) base = mix(base, tint * .84, .57);
    vec3 n = normalize(N);
    vec3 v = normalize(eye-P);
    if(dot(n,v)<0.0) n = -n;
    vec3 l = normalize(sun);
    float diffuse = max(dot(n,l),0.0);
    float k = kind == 5 ? .75 : .045;
    float power = kind == 5 ? 52.0 : 18.0;
    float specular = k * pow(max(dot(reflect(-l,n),v),0.0),power);
    vec3 light = night ? vec3(.34,.39,.61) : vec3(1);
    vec3 result = light * (base * (.67 + .52*diffuse) + specular);
    if(night){
        vec3 delta = lamp-P;
        float falloff = 1.0 / (1.0 + .48*dot(delta,delta));
        result += vec3(1,.68,.39)*base*falloff*(.4+1.7*max(dot(n,normalize(delta)),0.0));
    }
    if(kind == 7) result = night ? vec3(1,.9,.52) : tint;
    if(kind == 6 && night) result = vec3(1,.69,.34);
    fragColor = vec4(result,kind == 6 ? .48 : 1.0);
}
