#include "Renderer.hpp"

const void Renderer::Clear(){
    glClear(GL_COLOR_BUFFER_BIT);
}

const void Renderer::Draw(VertexArray &va, IndexBuffer &ib, Shader &shader)
{
    shader.Bind();
    va.Bind();
    ib.Bind();
    glDrawElements(GL_TRIANGLES, ib.getCount() ,GL_UNSIGNED_INT,nullptr);
}
