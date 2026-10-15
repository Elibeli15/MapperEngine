#pragma once

#include <stdint.h>

#include "MapperEngine/Layer.h"
#include "MapperEngine/Events/InputEvents.h"

#include "MapperEngine/Renderer/Renderer.h"

class OverlayLayer : public MapperEngine::Layer
{
public:
	OverlayLayer();
	virtual ~OverlayLayer();

	virtual void OnEvent(MapperEngine::Event& event) override;

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;
private:
	bool IsButtonHovered() const;

	bool OnMouseButtonPressed(MapperEngine::MouseButtonPressedEvent& event);
private:
	uint32_t m_Shader = 0;
	uint32_t m_VertexArray = 0;
	uint32_t m_VertexBuffer = 0;
	uint32_t m_IndexBuffer = 0;
	Renderer::Texture m_Texture;

	bool m_IsHovered = false;
	bool m_Pressed = true;
};