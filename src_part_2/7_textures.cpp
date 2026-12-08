#define GLFW_INCLUDE_NONE
#include "Renderer.hpp"
#include "Texture.hpp"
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
    // update with texture coordinates. Tell which part of the texture(image) should be sampled at a particular vertex. handles the resolution implicitly.
    float positions[]={
        -0.5f, -0.5f, 0.0f, 0.0f,
        0.5f, 0.5f, 1.0f, 1.0f,
        0.5f, -0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 1.0f
    };
    // Index Buffer
    unsigned int indices []={
        0,1,2,
        0,1,3 
    };


    // Projection Matrix- Used to project a vector to a subspace
    
    glm::mat4 proj= glm::ortho(-2.0f,2.0f,-1.5f,1.5f,-1.0f,1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    VertexArray va;
    VertexBuffer vb(positions,sizeof(positions));
    VertexBufferLayout layout;
    layout.Push<float>(2);
    layout.Push<float>(2);
    va.AddBuffer(vb,layout);
    IndexBuffer ib(indices,size(indices));
    Shader shader("resources/shaders/2_uniform.shader");
    Renderer renderer;

    Texture texture("resources/textures/ChernoLogo.jpg");
    texture.Bind();
    // Create an uniform to tell shader which texture slot to sample from (in this case 0 as that is the default value)
    shader.setUniform1i("u_Texture",0);
    shader.setUniformMat4f("u_MVP", proj);

    float r=0.4f;
    float increment= 0.05f;

    while (!glfwWindowShouldClose(window)){

        renderer.Clear();
        // shader.setUniform4f("u_color",r,0.5f,0.5f,1.0f);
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