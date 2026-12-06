#include <glad/glad.h>
#include <GLFW/glfw3.h>

class VertexBuffer{
    private:
        unsigned int m_RendererID;
    
    public:
        VertexBuffer(const void* data, unsigned int size);
        ~VertexBuffer();

        const void Bind();
        const void Unbind();

};