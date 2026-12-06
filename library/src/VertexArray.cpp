#include "VertexArray.hpp"

VertexArray::VertexArray(){
    glGenVertexArrays(1, &m_RendererID);
}

VertexArray::~VertexArray(){
    glDeleteBuffers(1,&m_RendererID);
}

const void VertexArray::Bind(){
    glDeleteVertexArrays(1,&m_RendererID);
}

const void VertexArray::Unbind(){
    glBindVertexArray(0);
}

void VertexArray::AddBuffer(VertexBuffer& vb,VertexBufferLayout& layout){
    this->Bind();
    vb.Bind();
    const auto& elements= layout.getElements();
    unsigned int offset=0;
    for(unsigned int i=0;i<elements.size();i++){
        const auto& element= elements[i];
        glVertexAttribPointer(i,element.count, element.type,element.normalized,layout.getStride(), (const void*)offset);
        glEnableVertexAttribArray(i);
        offset+=element.count * VertexBufferElement::getSizeOfType(element.type);
    }

} 