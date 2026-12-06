#include <iostream>
#include <unordered_map>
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
        void setUniform4f(const string& name, float v0, float v1, float v2, float v3);
    
    private:
        unsigned int getUniformLocation(const string& name);
        unsigned int CompileShader(unsigned int type, const string &source);
        unsigned int CreateShader(const string &vertexShader, const string &fragmentShader);
        ShaderProgramSource ParseShader(const string &filePath);

        
};