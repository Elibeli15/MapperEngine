#include "mppch.h"
#include "Platform/OpenGL/OpenGLTexture.h"

#include "stb_image.h"

namespace MapperEngine
{
    OpenGLTexture2D::OpenGLTexture2D(const uint32_t width, const uint32_t height)
        : m_Width(width), m_Height(height)
    {
        MAPPER_PROFILE_FUNCTION();

        m_InternalFormat = GL_RGBA8;
        m_DataFormat = GL_RGBA;
            
        glCreateTextures(GL_TEXTURE_2D, 1, &m_RendererID);
        glTextureStorage2D(m_RendererID, 1, m_InternalFormat, m_Width, m_Height);

        glTexParameteri(m_RendererID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(m_RendererID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

        glTexParameteri(m_RendererID, GL_TEXTURE_MIN_FILTER, GL_REPEAT);
        glTexParameteri(m_RendererID, GL_TEXTURE_MAG_FILTER, GL_REPEAT);
    }

    OpenGLTexture2D::OpenGLTexture2D(const std::string& path)
        : m_Path(path)
    {
        MAPPER_PROFILE_FUNCTION();

        int width, height, nrChannels;
        stbi_set_flip_vertically_on_load(true);

        stbi_uc* data = nullptr;
        {
            MAPPER_PROFILE_SCOPE("stbi_load - OpenGLTexture2D::OpenGLTexture2D(const std::string&)");
            data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);
        }
        if (data)
        {
            m_Width = width;
            m_Height = height;

            GLenum internalFormat = 0, dataFormat = 0;
            if (nrChannels == 4)
            {
                internalFormat = GL_RGBA8;
                dataFormat = GL_RGBA;
            }
            else if (nrChannels == 3)
            {
                internalFormat = GL_RGB8;
                dataFormat = GL_RGB;
            }

            m_InternalFormat = internalFormat;
            m_DataFormat = dataFormat;
            
            MAPPER_CORE_ASSERT(internalFormat & dataFormat, "Format not supported!");

            glCreateTextures(GL_TEXTURE_2D, 1, &m_RendererID);
            glTextureStorage2D(m_RendererID, 1, internalFormat, m_Width, m_Height);

            glTexParameteri(m_RendererID, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
            glTexParameteri(m_RendererID, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

            glTexParameteri(m_RendererID, GL_TEXTURE_MIN_FILTER, GL_REPEAT);
            glTexParameteri(m_RendererID, GL_TEXTURE_MAG_FILTER, GL_REPEAT);

            glTextureSubImage2D(m_RendererID, 0, 0, 0, m_Width, m_Height, dataFormat, GL_UNSIGNED_BYTE, data);
        } else {
            MAPPER_CORE_ERROR("Failed to load Texture!");
        }
        stbi_image_free(data);
    }

    OpenGLTexture2D::~OpenGLTexture2D()
    {
        MAPPER_PROFILE_FUNCTION();

        glDeleteTextures(1, &m_RendererID);
    }

    void OpenGLTexture2D::SetData(void* data, uint32_t size)
    {
        MAPPER_PROFILE_FUNCTION();

        MAPPER_CORE_ASSERT(size == m_Width * m_Height * m_DataFormat == GL_RGBA ? 4 : 3, "Data must be entire Texture!");
        glTextureSubImage2D(m_RendererID, 0, 0, 0, m_Width, m_Height, m_DataFormat, GL_UNSIGNED_BYTE, data);
    }

    void OpenGLTexture2D::Bind(uint32_t slot) const
    {
        MAPPER_PROFILE_FUNCTION();

        glBindTextureUnit(slot, m_RendererID);
    }

}