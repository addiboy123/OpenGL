#include <iostream>
#include <unordered_map>
#include "glm.hpp"
#include "gtc/matrix_transform.hpp"
using namespace std;

struct ShaderProgramSource{
    string VertexSource;
    string FragmentSource;
};

class Shader{
    private:
        unsigned int m_RenderedId;
        string m_FilePath;
        unordered_map<string,int> m_UniformLocationCache;
    public:
        Shader(const string& filepath);
        ~Shader();

        void Bind();
        void Unbind();

        // Set uniforms
        void setUniform1i(const string& name, int value);
        void setUniform1f(const string& name, float value);
        void setUniform4f(const string& name, float v0, float v1, float v2, float v3);
        void setUniformMat4f(const string& name, const glm::mat4& matrix);
    
    private:
        int getUniformLocation(const string& name);
        unsigned int CompileShader(unsigned int type, const string &source);
        unsigned int CreateShader(const string &vertexShader, const string &fragmentShader);
        ShaderProgramSource ParseShader(const string &filePath);

        
};