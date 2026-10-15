#pragma once

#include "MapperEngine/Layer.h"

class VoidLayer : public MapperEngine::Layer
{
public:
	VoidLayer() {}
	virtual ~VoidLayer() {}

	virtual void OnUpdate(float ts) override;
	virtual void OnRender() override;
};