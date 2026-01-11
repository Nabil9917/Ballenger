#version 330 core

in vec2 fragTexCoord;
in vec3 fragNormal;
in vec3 fragPosition;

uniform sampler2D lavaTexture;
uniform float time;

out vec4 fragColor;

void main() {
    // UV-Koordinaten verzerren, um einen "fließenden" Lava-Effekt zu erzeugen
    vec2 uv = fragTexCoord;
    uv.y += sin(uv.x * 10.0 + time) * 0.05;  // Horizontale Wellenbewegung
    uv.x += cos(uv.y * 5.0 + time * 0.5) * 0.03;  // Vertikale Verzerrung

    vec4 lavaColor = texture(lavaTexture, uv);

    // Glüh-Effekt hinzufügen
    float glow = 2.0;  // Pulsierendes Glühen
    lavaColor.rgb *= glow;

    fragColor = lavaColor;
}
