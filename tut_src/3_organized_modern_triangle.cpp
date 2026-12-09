#include <glad/glad.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;


struct ShaderProgramSource{
    string VertexSource;
    string FragmentSource;
};


// Shader File Parser
ShaderProgramSource ParseShader(const string &filePath){
    ifstream stream(filePath);

    enum class ShaderType{
        NONE =1,
        VERTEX=0,
        FRAGMENT=1
    };

    string line;
    stringstream ss[2];
    ShaderType type=ShaderType::NONE;

    while(getline(stream, line)){
        if(line.find("#shader")!=string::npos){
            if(line.find("vertex")!=string::npos){
                type= ShaderType::VERTEX;
            }
            else if(line.find("fragment")!=string::npos){
                type=ShaderType::FRAGMENT;
            }
        }
        else{
            ss[(int) type] << line << '\n';
        }
    }

    return {ss[0].str(),ss[1].str()};
}

// Shader Program Compilation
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
    glVertexAttribPointer(0, 2, GL_FLOAT,GL_FALSE,sizeof(float)*2, 0);
    glEnableVertexAttribArray(0);

    // Creating Shader
    ShaderProgramSource source=ParseShader("resources/shaders/Basic.shader");

    cout<< "Vertex Shader :- "<<endl;
    cout<< source.VertexSource<<endl;
    cout<< "Fragment Shader :- "<<endl;
    cout<< source.FragmentSource <<endl;

    unsigned int shader= CreateShader(source.VertexSource,source.FragmentSource);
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