#include "VertexBuffer.hpp"
#include "VertexBufferLayout.hpp"

class VertexArray{
    private:
        unsigned int m_RendererID;
    
    public:
        VertexArray();
        ~VertexArray();

        const void Bind();
        const void Unbind();
        void AddBuffer(VertexBuffer& vb,VertexBufferLayout& layout);


};