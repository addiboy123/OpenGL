#include <glad/glad.h>
#include <GLFW/glfw3.h>

class IndexBuffer{
    private:
        unsigned int m_RendererID;
        unsigned int m_count;
    
    public:
        IndexBuffer(const unsigned int* data, unsigned int count);
        ~IndexBuffer();

        const void Bind();
        const void Unbind();
        inline const unsigned int getCount(){return m_count;}

};