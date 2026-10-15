#pragma once

#include "MapperEngine/Layer.h"
#include "MapperEngine/Events/InputEvents.h"
#include "MapperEngine/Events/WindowEvents.h"

#include <glm/glm.hpp>

#include <stdint.h>

class AppLayer : public MapperEngine::Layer
{
public:
	AppLayer();
	virtual ~AppLayer();

	//virtual void OnAttach() override;

	virtual void OnEvent(MapperEngine::Event& event) override;

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;
private:
	bool OnMouseButtonPressed(MapperEngine::MouseButtonPressedEvent& event);
	bool OnMouseMoved(MapperEngine::MouseMovedEvent& event);
	bool OnWindowClosed(MapperEngine::WindowClosedEvent& event);
private:
	uint32_t m_Shader = 0;
	uint32_t m_VertexArray = 0;
	uint32_t m_VertexBuffer = 0;

	float m_Time = 0.0f;
	glm::vec2 m_MousePosition{ 0.0f };
	glm::vec2 m_FlamePosition{ 0.0f };
};
