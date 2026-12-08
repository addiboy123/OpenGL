#include "Shader.hpp"
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <glad/glad.h>


enum class ShaderType{
    NONE =1,
    VERTEX=0,
    FRAGMENT=1
};


Shader::Shader(const string& filepath):m_FilePath(filepath), m_RenderedId(0) {
    ShaderProgramSource source=this->ParseShader(filepath);
    m_RenderedId = this->CreateShader(source.VertexSource,source.FragmentSource);
    this->Bind();
}

Shader::~Shader() {
    glDeleteProgram(m_RenderedId);
}

void Shader::Bind() {
    glUseProgram(m_RenderedId);
}

void Shader::Unbind() {
    glUseProgram(0);
}

void Shader::setUniform1i(const string &name, int value){
    int location= this->getUniformLocation(name);
    glUniform1i(location,value);
}

void Shader::setUniform1f(const string &name, float value){
    int location= this->getUniformLocation(name);
    glUniform1f(location,value);
}

void Shader::setUniform4f(const string &name, float v0, float v1, float v2, float v3)
{
    int location= this->getUniformLocation(name);
    glUniform4f(location,v0,v1,v2,v3);
}

void Shader::setUniformMat4f(const string &name, const glm::mat4 &matrix){
    int location= this->getUniformLocation(name);
    glUniformMatrix4fv(location,1,GL_FALSE, &matrix[0][0]);
}

int Shader::getUniformLocation(const string &name){
    if(m_UniformLocationCache.find(name)!=m_UniformLocationCache.end()) return m_UniformLocationCache[name];
    int location= glGetUniformLocation(m_RenderedId,name.c_str());
    if(location==-1) cout<< "Warning: uniform '"<< name<<"' doesn't exist!"<<endl;
    
    m_UniformLocationCache[name]=location;
    return location;
}


// Shader File Parser
ShaderProgramSource Shader::ParseShader(const string &filePath){
    ifstream stream(filePath);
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

unsigned int Shader::CompileShader(unsigned int type, const string &source){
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

unsigned int Shader::CreateShader(const string &vertexShader, const string &fragmentShader){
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
