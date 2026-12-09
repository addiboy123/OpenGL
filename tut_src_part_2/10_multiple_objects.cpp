#define GLFW_INCLUDE_NONE
#include "Renderer.hpp"
#include "Texture.hpp"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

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

    // MVP matrix
    glm::mat4 proj= glm::ortho(-2.0f,2.0f,-1.5f,1.5f,-1.0f,1.0f);
    glm::mat4 view= glm::translate(glm::mat4(1.0f),glm::vec3(-0.25f,0,0)); 
    glm::vec3 model_translationA(0.2f,0.8f,0);
    glm::vec3 model_translationB(0.8f,0.8f,0);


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

    // ImGui setup
    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    const char* glsl_version = nullptr;
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls

    // Setup Dear ImGui style
    ImGuiStyle& style = ImGui::GetStyle();
    ImGui::StyleColorsDark();
    style.FrameRounding = 3.0f;
    style.GrabRounding = 3.0f;

    // Setup ImGui Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);


    while (!glfwWindowShouldClose(window)){
        renderer.Clear();

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        texture.Bind();

        {
            // obj1
            glm::mat4 model= glm::translate(glm::mat4(1.0f),model_translationA); 
            glm::mat4 mvp= proj*view*model;
            shader.setUniformMat4f("u_MVP", mvp);
            renderer.Draw(va,ib,shader);
        }
        {
            // obj2
            glm::mat4 model= glm::translate(glm::mat4(1.0f),model_translationB); 
            glm::mat4 mvp= proj*view*model;
            shader.setUniformMat4f("u_MVP", mvp);
            renderer.Draw(va,ib,shader);
        }

        ImGui::SliderFloat3("Translation A", &model_translationA.x, 0.0f, 1.0f);            
        ImGui::SliderFloat3("Translation B", &model_translationB.x, 0.0f, 1.0f);            

        // ImGui Rendering
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }
}
    // ImGui Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}