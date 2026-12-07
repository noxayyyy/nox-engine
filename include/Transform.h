/**
 * @file Transform.h
 * @brief Defines the component for managing an entity's position, rotation, and scale.
 */

#pragma once

#include "ECS.h"
#include "Game.h"
#include "Vector2D.h"

/**
 * @brief Stores an entity's position, velocity, scale, and rotation.
 * @details This is a fundamental component for any entity that exists in the game world.
 * Its position is updated based on its velocity each frame.
 */
struct Transform : public Component {
	/**
	 * @brief Enumeration for common rotation angles.
	 */
	enum Rotation { DEG_0, DEG_90, DEG_180, DEG_270 };

	Vector2D initPos, pos, vel; ///< Initial position, current position, and velocity vectors.
	int height;                 ///< The height of the entity's bounding box.
	int width;                  ///< The width of the entity's bounding box.
	float scale;                ///< The rendering scale.
	float speed;                ///< The movement speed multiplier.
	int angle;                  ///< The rotation angle in degrees.

	Transform();
	Transform(float x, float y);
	Transform(float scale);
	Transform(float x, float y, int w, int h, float scale);
	Transform(Vector2D vec);

	/**
	 * @brief Initializes the transform by setting its position.
	 */
	void init() override;
	/**
	 * @brief Updates the position based on velocity, delta time, and time scale.
	 */
	void update() override;
	/**
	 * @brief Resets the position to its initial state.
	 */
	void reload() override;

	/**
	 * @brief Rotates the transform by a predefined amount.
	 * @param rotation The rotation to apply (`DEG_90` or `DEG_180`).
	 * @param anticlockwise If true, rotates counter-clockwise.
	 */
	void rotate(Rotation rotation, bool anticlockwise);
	/**
	 * @brief Sets the transform's angle to a specific value.
	 * @param angle The new angle in degrees.
	 */
	void setAngle(double angle);

	/**
	 * @brief Creates a new 16-bit `SDL_Surface` rotated by 0, 90, 180, or 270 degrees, preserving
	 * any source colorkey.
	 * @param surface Source 16-bit surface to rotate.
	 * @param rot Cardinal rotation enum (`DEG_0`, `DEG_90`, `DEG_180`, `DEG_270`).
	 * @return Newly allocated rotated `SDL_Surface`, or nullptr on failure.
	 */
	static SDL_Surface* rotateSurface(SDL_Surface* surface, Rotation rot);
};
