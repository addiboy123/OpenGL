#define GLFW_INCLUDE_NONE
// #include <glad/glad.h>
// #include <GLFW/glfw3.h>
// #include "VertexBuffer.hpp"
// #include "VertexBufferLayout.hpp"
// #include "VertexArray.hpp"
// #include "IndexBuffer.hpp"
// #include "Shader.hpp"
#include "Renderer.hpp"
#include <iostream>

using namespace std;



int main(void){
    GLFWwindow* window;
    if (!glfwInit()) return -1;
    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window){
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { 
        cout << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }
    cout << "OpenGL Version: " << glGetString(GL_VERSION) << '\n';
    glfwSwapInterval(1);

    
{   // Temporary scope to deal with glfwTerminate error
    float positions[]={
        -0.5f,-0.5f, 
        0.5f, 0.5f, 
        0.5f,-0.5f, 
        -0.5f,0.5f
    };
    // Index Buffer
    unsigned int indices []={
        0,1,2, // 1st triangle
        0,1,3 // 2nd triangle
    };

    // Generating and binding a vertex array object
    VertexArray va;
    // Generating a vertex buffer
    VertexBuffer vb(positions,sizeof(positions));
    // Specifying the layout of the vertex data - Vertex Attribute
    VertexBufferLayout layout;
    layout.Push<float>(2);
    va.AddBuffer(vb,layout);

    // Index Buffer Object - IBO
    IndexBuffer ib(indices,size(indices));

    // Creating Shader
    Shader shader("resources/shaders/2_uniform.shader");
    float r=0.4f;
    float increment= 0.05f;

    Renderer renderer;

    // Main Loop
    while (!glfwWindowShouldClose(window)){

        renderer.Clear()
       ; // color uniform - Uniforms are fetched into GPU from CPU per draw call
        // glUniform4f(location,r,0.5f,0.5f,1.0f);
        shader.setUniform4f("u_color",r,0.5f,0.5f,1.0f);
        renderer.Draw(va,ib,shader);

        if(r>=1.0f)increment=-0.05f;
        else if(r<=0.0f) increment=0.05f;

        r+=increment;

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
    glfwTerminate();
    return 0;
}