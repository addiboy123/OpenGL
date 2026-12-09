#include <vector>
#include <glad/glad.h>

using namespace std;
// These are attributes of a single vertex.
struct VertexBufferElement{
    unsigned int type;
    unsigned int count;
    unsigned char normalized;

    static unsigned int getSizeOfType(unsigned int type);
};
class VertexBufferLayout{
    private:
        vector<VertexBufferElement> m_Elements;
        unsigned int m_Stride;
    public:
        VertexBufferLayout();

        template<typename T>
        void Push(unsigned int count);
        const inline unsigned int getStride(){return m_Stride;}
        const inline vector<VertexBufferElement> getElements(){return m_Elements;}
};