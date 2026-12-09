#include "VertexArray.hpp"
#include "IndexBuffer.hpp"
#include "Shader.hpp"



class Renderer{
    private:
    public:
        const void Clear();
        const void Draw(VertexArray& va, IndexBuffer& ib, Shader& shader);
};