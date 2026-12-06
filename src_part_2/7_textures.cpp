#define GLFW_INCLUDE_NONE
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

    
{
    float positions[]={
        -0.5f,-0.5f, 
        0.5f, 0.5f, 
        0.5f,-0.5f, 
        -0.5f,0.5f
    };
    // Index Buffer
    unsigned int indices []={
        0,1,2,
        0,1,3 
    };


    VertexArray va;
    VertexBuffer vb(positions,sizeof(positions));
    VertexBufferLayout layout;
    layout.Push<float>(2);
    va.AddBuffer(vb,layout);
    IndexBuffer ib(indices,size(indices));
    Shader shader("resources/shaders/2_uniform.shader");
    Renderer renderer;

    float r=0.4f;
    float increment= 0.05f;

    while (!glfwWindowShouldClose(window)){

        renderer.Clear();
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