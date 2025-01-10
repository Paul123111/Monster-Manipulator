#include "PlayerHolder.h"
#include <assert.h>

PlayerHolder* PlayerHolder::m_s_Instance = nullptr;

PlayerHolder::PlayerHolder() {
	assert(m_s_Instance == nullptr);
	m_s_Instance = this;
}

Player& PlayerHolder::getPlayer() {
	auto& player = m_s_Instance->m_Player;
	return player;
}