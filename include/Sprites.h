/**
 * @file Sprites.h
 * @brief Defines the component for rendering a static sprite surface.
 */

#pragma once

#include "ECS.h"
#include "TextureManager.h"
#include "Transform.h"
#include <SDL2/SDL.h>

/**
 * @brief A component that gives an entity a visual representation using an `SDL_Surface`.
 * @details Responsible for blitting a surface at the entity's `Transform` position and scale.
 */
struct Sprites : public Component {
	friend struct Animator;

public:
	/**
	 * @brief Constructs a sprite from an image file path.
	 * @param surface_path The file path to the sprite image.
	 */
	Sprites(const char* surface_path);
	/**
	 * @brief Declared constructor for animated sprites (unimplemented on this branch; use
	 * Animator instead).
	 * @param surface_path The file path to the sprite sheet.
	 * @param nFrames The number of frames in the animation.
	 * @param mSpeed The delay in milliseconds between frames.
	 * @param loop Whether the animation should loop.
	 */
	Sprites(const char* surface_path, int nFrames, int mSpeed, bool loop);
	~Sprites();

	/**
	 * @brief Initializes the sprite, getting the entity's transform and computing source bounds.
	 */
	void init() override;
	/**
	 * @brief Updates the destination rectangle for rendering based on the transform.
	 */
	void update() override;
	/**
	 * @brief Draws the sprite's current surface to the screen.
	 */
	void draw() override;
	/**
	 * @brief Recalculates the sprite's source dimensions from the transform width and height.
	 */
	void recalcSpriteDimensions();

private:
	Transform* transform;
	SDL_Surface* surface;
	SDL_Rect srcRect, destRect;

	/**
	 * @brief Loads and assigns a new surface to this sprite.
	 * @param surface_path The file path to the sprite image.
	 */
	void setSurface(const char* surface_path);
};
