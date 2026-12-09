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
    float positions[]={
        -0.5f, -0.5f, 0.0f, 0.0f,
        0.5f, 0.5f, 1.0f, 1.0f,
        0.5f, -0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 1.0f
    };
    unsigned int indices []={
        0,1,2,
        0,1,3 
    };

    // MVP matrix = M*V*P :- Model * View * Projection matrices

    // Projection Matrix- Used to project a vector to a subspace
    // We define here our window size (or our view subspace size), positon matrix is just the points in space, 
    glm::mat4 proj= glm::ortho(-2.0f,2.0f,-1.5f,1.5f,-1.0f,1.0f); // The projection matrix we get by this function, when multiplied by our position matrix, gets the projections of points to the 2D space and maps the entire thing b/w -1 to 1 (normalizes it) so openGL can render that to our actual screen.

    // View Matrix:- Defines the position and translations of Camera (since we really cannot move the camera, we move the object in the opposite direction- in this case we move object 0.25 units left, which give illusion that camera has moved 0.25 units right.)
    glm::mat4 view= glm::translate(glm::mat4(1.0f),glm::vec3(-0.25f,0,0)); 
    
    // Model Matrix:- transformation matrix—typically 4×4—that moves an object from its own local coordinate system ("model space") into a shared scene coordinate system ("world space").
    glm::mat4 model= glm::translate(glm::mat4(1.0f),glm::vec3(0.8f,0.8f,0)); 

    glm::mat4 mvp= proj*view*model;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);

    VertexArray va;
    VertexBuffer vb(positions,sizeof(positions));
    VertexBufferLayout layout;
    layout.Push<float>(2);
    layout.Push<float>(2);
    va.AddBuffer(vb,layout);
    IndexBuffer ib(indices,size(indices));
    Shader shader("resources/shaders/3_projection.shader");
    Renderer renderer;
    Texture texture("resources/textures/ChernoLogo.jpg");
    
    shader.setUniform1i("u_Texture",0);
    // set uniform to pass in the MVP matrix
    shader.setUniformMat4f("u_MVP", mvp);

    float r=0.4f;
    float increment= 0.05f;

    while (!glfwWindowShouldClose(window)){

        renderer.Clear();
        // shader.setUniform4f("u_color",r,0.5f,0.5f,1.0f);
        texture.Bind();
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