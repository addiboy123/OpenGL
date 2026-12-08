#shader vertex
#version 330 core 
layout(location = 0) in vec4 position;
layout(location = 1) in vec2 texCoord;

out vec2 v_TexCoord; //outputting to fragment shader

// Model View Projection Matrix
uniform mat4 u_MVP;

void main(){ 
    gl_Position = u_MVP * position;
    v_TexCoord = texCoord;
};


#shader fragment
#version 330 core 
layout(location = 0) out vec4 color;

// inputting texture coordinate from vertex shader
in vec2 v_TexCoord;

// variables starting from u_ are uniform variables (just a convention)
uniform vec4 u_color;
uniform sampler2D u_Texture;
void main(){ 
    vec4 texColor= texture(u_Texture, v_TexCoord);
    // color = u_color;
    color= texColor; 
};