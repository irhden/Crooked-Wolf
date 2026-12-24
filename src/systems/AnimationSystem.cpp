#include "Crooked Wolf/systems/AnimationSystem.h"
#include <cmath>
#include <algorithm>

AnimationSystem::AnimationSystem(sf::Sprite& sprite, const AnimationConfig& config) 
	: sprite(sprite), config(config) {
	// По умолчанию анимация в состоянии покоя:
	setState(AnimationState::Idle);
	setTexture(this->config.idleTexture);
}


void AnimationSystem::update(float dt) {
	timer += dt;
	animationScale = 1.f;

	switch (state) {
	case AnimationState::Idle:
		updateIdle();
		break;
	case AnimationState::Move:
		updateMove();
		break;
	case AnimationState::Attack:
		updateAttack();
		break;
	case AnimationState::Death:
		updateDeath();
		break;
	}

	updateFlash();
}


bool AnimationSystem::setState(AnimationState newState) {
	// Если состояние такое же, то просто пропускаем смену состояний и возвращаем false:
	if (state == newState)
		return false;

	// Обнуляем основные параметры и меняем состояние:
	state = newState;
	timer = 0.f;
	finished = false;

	// Изменяем текстуру под текущее состояние:
	switch (state) {
	case AnimationState::Idle:
		setTexture(config.idleTexture);
		break;


	case AnimationState::Move:
		setTexture(config.moveTexture);
		break;


	case AnimationState::Attack:
		duration = config.attackDuration;
		setTexture(config.attackTexture);
		break;


	case AnimationState::Death:
		duration = config.deathDuration;
		setTexture(config.deathTexture);
		break;
	}

	// Состояние было изменено:
	return true;
}


void AnimationSystem::setDirection(float x) {
	// Отзеркаливаем направление и тем самым отзеркаливаем спрайт:
	if (x > 0.f)
		directionX = 1.f;
	else if (x < 0.f)
		directionX = -1.f;
}


float AnimationSystem::getDirection() const {	return directionX;	}


float AnimationSystem::getAnimationScale() const {	return animationScale;	}


bool AnimationSystem::isFinished() const {	return finished;	}


void AnimationSystem::updateIdle() {
	// Пока что ничего, тк нету полноценной анимации :D
}


void AnimationSystem::updateMove() {
	float pulseSpeed = 8.f;		// Скорость пульсации.

	// Рассчитываем коэффициент пульсации. sin() даёт значение от -1 до 1.
	// Поэтому результат будет примерно: (1 - 0.05 = 0.95) и  (1 + 0.05 = 1.05)
	// То есть, объект будет становиться на 5% меньше и на 5% больше.
	animationScale = 1.f + std::sin(timer * pulseSpeed) * 0.05f;
}


void AnimationSystem::updateAttack() {
	if (timer >= duration) {
		finished = true;
	}
}


void AnimationSystem::updateDeath() {
	float progress = timer / duration;
	progress = std::clamp(progress, 0.f, 1.f);

	for (AnimationConfig::AnimationEffect effect : config.deathEffects) {
		switch (effect) {
		case AnimationConfig::AnimationEffect::None:
			break;

		case AnimationConfig::AnimationEffect::Rotate:
			applyRotation(progress);
			break;

		case AnimationConfig::AnimationEffect::Fade:
			applyFade(progress);
			break;

		case AnimationConfig::AnimationEffect::Pulse:
			applyPulse(progress);
			break;
		}
	}

	if (progress >= 1.f) {
		finished = true;
	}
}

void AnimationSystem::updateFlash() {
	if (timer >= duration) {
		sprite.setColor(sf::Color::White);
		finished = true;
	}
}


void AnimationSystem::setTexture(const sf::Texture* texture) {
	// Проверка на наличие текстуры:
	if (texture)
		sprite.setTexture(*texture, true); 
}


void AnimationSystem::applyPulse(float progress) {
	// Рассчитываем дополнительный масштаб для эффекта:
	animationScale = 1.f + std::sin(progress * 3.14159f) * 0.05f;
}


void AnimationSystem::applyFade(float progress) {
	sf::Color color = sprite.getColor();
	color.a = static_cast<sf::Uint8>(255.f * (1.f - progress));

	sprite.setColor(color);
}


void AnimationSystem::applyRotation(float progress) {
	sprite.setRotation(180.f * progress);
}

void AnimationSystem::applyFlash() {
	timer = 0.f;
	duration = config.flashDuration;
	finished = false;
	sprite.setColor(sf::Color::Red);
}
