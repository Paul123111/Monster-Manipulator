#include "UIComponent.h"

using namespace sf;

UIComponent::UIComponent(float transformX, float transformY) : m_Transform(transformX, transformY), m_Resolution(VideoMode::getDesktopMode().width, VideoMode::getDesktopMode().height) {}

// for when transform doesn't need to be specified
UIComponent::UIComponent() : m_Transform(0, 0), m_Resolution(VideoMode::getDesktopMode().width, VideoMode::getDesktopMode().height) {}

Vector2f UIComponent::getTransform() {
	return m_Transform;
}

void UIComponent::setTransform(Vector2f transform) {
	m_Transform = transform;
}

void UIComponent::setTransform(float transformX, float transformY) {
	m_Transform.x = transformX;
	m_Transform.y = transformY;
}