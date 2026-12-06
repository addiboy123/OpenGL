#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
using namespace std;

// Shader Programs
unsigned int CompileShader(unsigned int type, const string &source){
   unsigned int id=  glCreateShader(type);
   const char* src= source.c_str();
   glShaderSource(id,1, &src, nullptr);
   glCompileShader(id);

    // Error handling
    int result;
    glGetShaderiv(id,GL_COMPILE_STATUS,&result);
    if(!result){ // or if(result==GL_FALSE)
        int length;
        glGetShaderiv(id,GL_INFO_LOG_LENGTH,&length);
        vector<char> message(length);
        glGetShaderInfoLog(id,length,&length,message.data());
        cout << "Failed to compile "<< (type==GL_VERTEX_SHADER? "Vertex":"Fragement")<< "Shader"<<endl;
        cout << message.data() << endl;
        
        glDeleteShader(id);
        return 0;
        
    }

   return id;
}

unsigned int CreateShader(const string &vertexShader, const string &fragmentShader){
    unsigned int program = glCreateProgram();
    unsigned int vs= CompileShader(GL_VERTEX_SHADER,vertexShader);
    unsigned int fs= CompileShader(GL_FRAGMENT_SHADER,fragmentShader);

    // Attach shader to program
    glAttachShader(program,vs);
    glAttachShader(program,fs);
    glLinkProgram(program);
    glValidateProgram(program);

    // Delete intermediate shaders, as they have been linkedto program
    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}



int main(void){
    GLFWwindow* window;
    if (!glfwInit()) return -1;

    window = glfwCreateWindow(640, 480, "Hello World", NULL, NULL);
    if (!window){
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    // Initialize GLAD AFTER creating the context
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { 
        cout << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }
    cout << "OpenGL Version: " << glGetString(GL_VERSION) << '\n';


    float positions[]={
        -0.5f,-0.5f,
        0.0f, 0.5f,
        0.5f,-0.5f
    };

    // Generatinga and binding a vertex araay object

    unsigned int vao;
    glGenVertexArrays(1,&vao);
    glBindVertexArray(vao);

    // Generatinga a vertex buffer
    unsigned int buffer ; // buffer id 
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER,sizeof(positions), positions, GL_STATIC_DRAW);

    // Specifying the layout of the vertex data - Vertex Attribute
    glVertexAttribPointer(0,2, GL_FLOAT,GL_FALSE,sizeof(float)*2, 0); //index,count of points in an attribute,type,normalized, sride-size of a vertex, offset- distance of an attribute from start of a vertex.
    glEnableVertexAttribArray(0);

    // Creating Shader
    string vertexShader =
    "#version 330 core \n"
    "layout(location = 0) in vec4 position;\n"
    "void main(){ \n"
    "gl_Position = position; \n"
    "}\n";
    string fragmentShader =
    "#version 330 core \n"
    "layout(location = 0) out vec4 color;\n"
    "void main(){ \n"
    "color = vec4(1.0,0.0,0.0,1.0); \n"
    "}\n";
    unsigned int shader= CreateShader(vertexShader,fragmentShader);
    glUseProgram(shader);

    // Main Loop
    while (!glfwWindowShouldClose(window)){
        glClear(GL_COLOR_BUFFER_BIT);

        glDrawArrays(GL_TRIANGLES,0,3);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteProgram(shader);
    glfwTerminate();
    return 0;
}