#version 400

uniform vec3 EyePos;
uniform vec3 LightPos;
uniform vec3 LightColor;
uniform vec3 DiffuseColor;
uniform vec3 SpecularColor;
uniform vec3 AmbientColor;
uniform float SpecularExp;

// Lava-Lichtquelle für begrenzte Beleuchtung
uniform vec3 LavaLightPos;
uniform vec3 LavaLightColor;
uniform float LavaIntensity;
uniform float LavaHeight;

// Terrain-Texturen
uniform sampler2D MixTex;
uniform sampler2D DetailTex[2];
uniform vec3 Scaling;
uniform float k = 100.0;

in vec3 Position;
in vec3 Normal;
in vec2 Texcoord;

out vec4 FragColor;

float sat(in float a) {
    return clamp(a, 0.0, 1.0);
}

void main() {
    vec3 N = normalize(Normal);
    vec3 L = normalize(LightPos);
    vec3 D = EyePos - Position;
    float Dist = length(D);
    vec3 E = D / Dist;
    vec3 R = reflect(-L, N);

    // Normales Licht
    vec3 DiffuseComponent = LightColor * DiffuseColor * sat(dot(N, L));
    vec3 SpecularComponent = LightColor * SpecularColor * pow(sat(dot(R, E)), SpecularExp);

    // === Lava-Glow Berechnung (Begrenztes Licht nur nahe an Lava) ===
    float distanceToLava = abs(Position.y - LavaHeight);
    float glowFactor = smoothstep(0.0, 0.5, 1.0 - distanceToLava); // Leuchten nur nahe der Lava

    vec3 LavaDir = normalize(LavaLightPos - Position);
    float LavaDistance = length(LavaLightPos - Position);
    float LavaAttenuation = 1.0 / (LavaDistance * LavaDistance + 1.0);

    vec3 LavaDiffuse = LavaLightColor * sat(dot(N, LavaDir)) * LavaAttenuation * LavaIntensity * glowFactor;
    vec3 LavaAmbient = LavaLightColor * 0.2 * LavaIntensity * glowFactor;

    // === Texturierung ===
    vec2 tiledCoords = Texcoord * k;
    vec4 mixtex = texture(MixTex, Texcoord);
    vec4 grass = texture(DetailTex[0], tiledCoords);
    vec4 rock = texture(DetailTex[1], tiledCoords);

    // === Endgültige Farbkomposition mit begrenztem Lava-Glow ===
    vec3 finalColor = (DiffuseComponent + AmbientColor + SpecularComponent + LavaDiffuse + LavaAmbient);
    FragColor = mix(grass, rock, mixtex) * vec4(finalColor, 1.0);
}