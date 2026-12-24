#pragma once
#include <SFML/System/Vector2.hpp>
#include <cmath>

namespace math {
	constexpr float PI = 3.14159265f;
	constexpr float TWO_PI = 6.2831853f;	// Полный круг в радианах.

	// Вычисляет длину (модуль) вектора:
	inline float lengthVector(sf::Vector2f v) {
		return std::sqrt(v.x * v.x + v.y * v.y);
	}


	// Нормализация вектора, чтобы скорость по диагонали не была больше:
	inline sf::Vector2f normalizeVector(sf::Vector2f v) {
		float length = lengthVector(v);
		// Нормализуем вектор только, когда есть движение:
		if (length == 0) return { 0.f, 0.f };
		return v / length;
	}


	// Скалярное произведение двух векторов:
	inline float dotProduct(const sf::Vector2f& a, const sf::Vector2f& b) {
		return a.x * b.x + a.y * b.y;
	}


	// Квадрат длины: для сравнений "ближе/дальше" корень не нужен:
	inline float lengthSq(const sf::Vector2f& v) { return dotProduct(v, v); }


	// Превращает угол в радианах в единичный вектор, который смотрит в эту сторону:
	inline sf::Vector2f fromAngle(float a) { return { std::cos(a), std::sin(a) }; }


	// Приводит угол к диапазону [-PI, PI]:
	inline float wrapAngle(float a) {
		while (a > PI)  a -= TWO_PI;
		while (a < -PI) a += TWO_PI;
		return a;
	}


	// Поворачивает cur к target по кратчайшей дуге на долю t (0..1) от разницы углов.
	// Результат всегда единичной длины:
	inline sf::Vector2f turnToward(const sf::Vector2f& cur, const sf::Vector2f& target, float t) {
		float a = std::atan2(cur.y, cur.x);
		float diff = wrapAngle(std::atan2(target.y, target.x) - a);
		return fromAngle(a + diff * t);
	}
}
