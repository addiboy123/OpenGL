#include<string>

using namespace std;
class Texture{
    private:
        unsigned int m_Renderer_id;
        string m_File_Path;
        unsigned char* m_LocalBuffer;
        int m_Width, m_Height, m_BPP;
    
    public:
        Texture(const string& path);
        ~Texture();

        const void Bind(unsigned int slot=0);
        const void Unbind();

        const inline int getWidth(){return m_Width;}
        const inline int getHeight(){return m_Height;}



};