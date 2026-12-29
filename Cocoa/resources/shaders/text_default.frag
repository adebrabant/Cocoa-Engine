#version 330 core

in vec4 v_Color;
in vec2 v_TexCoord;
flat in uint v_TexIndex;

uniform sampler2D u_Textures[32];

out vec4 v_FragColor;

void main() {
    int textureIndex = int(v_TexIndex);
    vec4 textureColor = v_Color;

    switch(textureIndex)
    {
        case  0: textureColor *= texture(u_Textures[0], v_TexCoord); break;
        case  1: textureColor *= texture(u_Textures[1], v_TexCoord); break;
        case  2: textureColor *= texture(u_Textures[2], v_TexCoord); break;
        case  3: textureColor *= texture(u_Textures[3], v_TexCoord); break;
        case  4: textureColor *= texture(u_Textures[4], v_TexCoord); break;
        case  5: textureColor *= texture(u_Textures[5], v_TexCoord); break;
        case  6: textureColor *= texture(u_Textures[6], v_TexCoord); break;
        case  7: textureColor *= texture(u_Textures[7], v_TexCoord); break;
        case  8: textureColor *= texture(u_Textures[8], v_TexCoord); break;
        case  9: textureColor *= texture(u_Textures[9], v_TexCoord); break;
        case 10: textureColor *= texture(u_Textures[10], v_TexCoord); break;
        case 11: textureColor *= texture(u_Textures[11], v_TexCoord); break;
        case 12: textureColor *= texture(u_Textures[12], v_TexCoord); break;
        case 13: textureColor *= texture(u_Textures[13], v_TexCoord); break;
        case 14: textureColor *= texture(u_Textures[14], v_TexCoord); break;
        case 15: textureColor *= texture(u_Textures[15], v_TexCoord); break;
        case 16: textureColor *= texture(u_Textures[16], v_TexCoord); break;
        case 17: textureColor *= texture(u_Textures[17], v_TexCoord); break;
        case 18: textureColor *= texture(u_Textures[18], v_TexCoord); break;
        case 19: textureColor *= texture(u_Textures[19], v_TexCoord); break;
        case 20: textureColor *= texture(u_Textures[20], v_TexCoord); break;
        case 21: textureColor *= texture(u_Textures[21], v_TexCoord); break;
        case 22: textureColor *= texture(u_Textures[22], v_TexCoord); break;
        case 23: textureColor *= texture(u_Textures[23], v_TexCoord); break;
        case 24: textureColor *= texture(u_Textures[24], v_TexCoord); break;
        case 25: textureColor *= texture(u_Textures[25], v_TexCoord); break;
        case 26: textureColor *= texture(u_Textures[26], v_TexCoord); break;
        case 27: textureColor *= texture(u_Textures[27], v_TexCoord); break;
        case 28: textureColor *= texture(u_Textures[28], v_TexCoord); break;
        case 29: textureColor *= texture(u_Textures[29], v_TexCoord); break;
        case 30: textureColor *= texture(u_Textures[30], v_TexCoord); break;
        case 31: textureColor *= texture(u_Textures[31], v_TexCoord); break;
    }

    v_FragColor = textureColor;
}
