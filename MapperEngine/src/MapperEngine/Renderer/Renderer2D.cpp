#include "mppch.h"
#include "MapperEngine/Renderer/Renderer2D.h"

#include "MapperEngine/Renderer/VertexArray.h"
#include "MapperEngine/Renderer/Shader.h"
#include "MapperEngine/Renderer/RenderCommand.h"

#include <glm/gtc/matrix_transform.hpp>

namespace MapperEngine
{

    struct Renderer2DStorage
    {
        Ref<VertexArray> QuadVertexArray;
        Ref<Shader> TextureShader;
        Ref<Texture2D> WhiteTexture;
    };

    static Renderer2DStorage* s_Data;

    void Renderer2D::Init()
    {
        MAPPER_PROFILE_FUNCTION();

        s_Data = new Renderer2DStorage();
        s_Data->QuadVertexArray = VertexArray::Create();

	    float vertices[5 * 4] = {
	    	-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
	    	 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
	    	 0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
	    	-0.5f,  0.5f, 0.0f, 0.0f, 1.0f
	    };

	    Ref<VertexBuffer> vertexBuffer;
	    vertexBuffer = VertexBuffer::Create(vertices, sizeof(vertices));
	    BufferLayout layout = {
	    	{ ShaderDataType::Float3, "a_Position" },
	    	{ ShaderDataType::Float2, "a_TexCoords" }
	    };

	    vertexBuffer->SetLayout(layout);
	    s_Data->QuadVertexArray->AddVertexBuffer(vertexBuffer);

	    uint32_t indices[6] = { 0, 1, 2, 2, 3, 0 };
	    Ref<IndexBuffer> indexBuffer;
	    indexBuffer = IndexBuffer::Create(indices, 6);
	    s_Data->QuadVertexArray->SetIndexBuffer(indexBuffer);

        s_Data->WhiteTexture = Texture2D::Create(1, 1);
        uint32_t whiteTextureData = 0xffffffff;
        s_Data->WhiteTexture->SetData(&whiteTextureData, sizeof(uint32_t));

        s_Data->TextureShader = Shader::Create("assets/shaders/ColorTexture.glsl");
        s_Data->TextureShader->Bind();
        s_Data->TextureShader->SetInt("u_Texture", 0);

    }

    void Renderer2D::Shutdown()
    {
        MAPPER_PROFILE_FUNCTION();

        delete s_Data;
    }

    void Renderer2D::BeginScene(const OrthographicCamera& camera)
    {   
        MAPPER_PROFILE_FUNCTION();

        s_Data->TextureShader->Bind();
        s_Data->TextureShader->SetMat4("u_ViewProjection", camera.GetViewProjectionMatrix());
    }

    void Renderer2D::EndScene()
    {
        MAPPER_PROFILE_FUNCTION();


    }


    // DrawQuad
    void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4 color)
    {
        DrawQuad({ position.x, position.y, 0.0f }, size, color);
    }

    void Renderer2D::DrawQuad(const glm::vec3& position, const glm::vec2& size, const glm::vec4 color)
    {
        MAPPER_PROFILE_FUNCTION();

        glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) * glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
        
        DrawQuad(transform, color);
    }

    void Renderer2D::DrawQuad(const glm::vec2& position, const glm::vec2& size, Ref<Texture2D> texture, const glm::vec4& tintColor, float tilingFactor)
    {
        DrawQuad({ position.x, position.y, 0.0f }, size, texture, tintColor, tilingFactor);
    }

    void Renderer2D::DrawQuad(const glm::vec3& position, const glm::vec2& size, Ref<Texture2D> texture, const glm::vec4& tintColor, float tilingFactor)
    {
        MAPPER_PROFILE_FUNCTION();

        glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) * glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
        
        DrawQuad(transform, texture, tintColor, tilingFactor);
    }

    // Uniform Setting and actual Drawing
    void Renderer2D::DrawQuad(const glm::mat4& transform, const glm::vec4 color)
    {
        MAPPER_PROFILE_FUNCTION();

        s_Data->TextureShader->SetFloat4("u_Color", color);
        s_Data->TextureShader->SetFloat("u_TilingFactor", 1.0f);
        s_Data->TextureShader->SetMat4("u_Transform", transform);

        s_Data->WhiteTexture->Bind();

        s_Data->QuadVertexArray->Bind();
        RenderCommand::DrawIndexed(s_Data->QuadVertexArray);
    }

    void Renderer2D::DrawQuad(const glm::mat4& transform, Ref<Texture2D> texture, const glm::vec4& tintColor, float tilingFactor)
    {
        MAPPER_PROFILE_FUNCTION();

        s_Data->TextureShader->SetFloat4("u_Color", tintColor);
        s_Data->TextureShader->SetFloat("u_TilingFactor", tilingFactor);
        s_Data->TextureShader->SetMat4("u_Transform", transform);

        texture->Bind();

        s_Data->QuadVertexArray->Bind();
        RenderCommand::DrawIndexed(s_Data->QuadVertexArray);
    }


    // DrawRotatedQuad
    void Renderer2D::DrawRotatedQuad(const glm::vec2& position, const glm::vec2& size, const float rotation, const glm::vec4 color)
    {
        DrawRotatedQuad({ position.x, position.y, 0.0f }, size, rotation, color);
    }

    void Renderer2D::DrawRotatedQuad(const glm::vec3& position, const glm::vec2& size, const float rotation, const glm::vec4 color)
    {
        MAPPER_PROFILE_FUNCTION();

        glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) * glm::rotate(glm::mat4(1.0f), rotation, { 0.0f, 0.0f, 1.0f }) * glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
        
        DrawQuad(transform, color);
    }

    void Renderer2D::DrawRotatedQuad(const glm::vec2& position, const glm::vec2& size, const float rotation, Ref<Texture2D> texture, const glm::vec4& tintColor, float tilingFactor)
    {
        DrawRotatedQuad({ position.x, position.y, 0.0f }, size, rotation, texture, tintColor, tilingFactor);
    }

    void Renderer2D::DrawRotatedQuad(const glm::vec3& position, const glm::vec2& size, const float rotation, Ref<Texture2D> texture, const glm::vec4& tintColor, float tilingFactor)
    {
        MAPPER_PROFILE_FUNCTION();

        glm::mat4 transform = glm::translate(glm::mat4(1.0f), position) * glm::rotate(glm::mat4(1.0f), rotation, { 0.0f, 0.0f, 1.0f }) * glm::scale(glm::mat4(1.0f), { size.x, size.y, 1.0f });
        
        DrawQuad(transform, texture, tintColor, tilingFactor);
    }

}