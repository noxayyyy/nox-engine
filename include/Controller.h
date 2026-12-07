/**
 * @file Controller.h
 * @brief Defines a GPIO button input controller component for player-controlled entities.
 */

#pragma once

#include "Collider.h"
#include "ECS.h"
#include <csignal>
#include <cstdio>
#include <unordered_map>

/**
 * @brief Translates `/dev/buttons` GPIO input (buttons 2-5) into cardinal entity movement.
 * @details Reads cached button states from `Game::getBtnState()` and updates the entity's
 * Transform velocity and angle, reverting if the new direction collides with a wall.
 */
struct Controller : public Component {
public:
	Controller();
	~Controller();

	/**
	 * @brief Initializes the controller, grabbing the entity's Transform and Collider.
	 */
	void init() override;
	/**
	 * @brief Applies cardinal velocity and angle to Transform based on `Game::getBtnState(2..5)`.
	 */
	void update() override;
	/**
	 * @brief Resets the controller's state.
	 */
	void reload() override;

private:
	Vector2D lastVel;
	int lastAngle;
	Transform* transform;
	Collider* collider;
};
