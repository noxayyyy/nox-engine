/**
 * @file TextureManager.h
 * @brief A static utility class for loading and blitting SDL software surfaces.
 */

#pragma once

#include "Game.h"
#include <SDL2/SDL_render.h>

// #include <SDL2/SDL_ttf.h>

/**
 * @brief Provides a centralized, static interface for all surface-based rendering operations.
 * @details Loads images into 16-bit `RGB565` `SDL_Surface`s with magenta colorkey transparency,
 * creates solid-color surfaces, and blits them (with optional scaling or software rotation) onto
 * `Game::screen`.
 */
struct TextureManager {
public:
	// static TTF_Font* font; ///< The global font used for text rendering.

	/**
	 * @brief Gets the dimensions of an image file by temporarily loading its surface.
	 * @param fileName The path to the image file.
	 * @return An SDL_Point containing the width and height.
	 */
	static SDL_Point GetSizeOfSurface(const char* fileName);
	/**
	 * @brief Loads an image into an `RGB565` `SDL_Surface` with magenta colorkey transparency.
	 * @param fileName The path to the image file.
	 * @return A pointer to the converted SDL_Surface, or nullptr on failure.
	 */
	static SDL_Surface* LoadSurface(const char* fileName);
	// static SDL_Texture* LoadTexture(const SDL_Colour colour, const char* text);
	/**
	 * @brief Creates a solid-color rectangular `RGB565` surface.
	 * @param rect The dimensions of the surface to create.
	 * @param colour The fill color of the surface.
	 * @return A pointer to the created SDL_Surface.
	 */
	static SDL_Surface* LoadSurface(SDL_Rect& rect, SDL_Colour colour);
	/**
	 * @brief Blits and scales a portion of a surface onto `Game::screen`.
	 * @param surface The source surface.
	 * @param src The source rectangle defining the portion to draw.
	 * @param dest The destination rectangle on the screen.
	 */
	static void DrawSurface(SDL_Surface* surface, SDL_Rect& src, SDL_Rect& dest);
	/**
	 * @brief Blits an entire surface onto `Game::screen`.
	 * @param surface The source surface.
	 * @param dest The destination rectangle on the screen.
	 */
	static void DrawSurface(SDL_Surface* surface, SDL_Rect& dest);
	/**
	 * @brief Blits a portion of a surface onto `Game::screen` using software pixel rotation.
	 * @param surface The source surface.
	 * @param src The source rectangle.
	 * @param dest The destination rectangle.
	 * @param angle The rotation angle in degrees.
	 */
	static void
	DrawSurface(SDL_Surface* surface, SDL_Rect& src, SDL_Rect& dest, const double angle);
	/**
	 * @brief Blits an entire surface onto `Game::screen` using software pixel rotation.
	 * @param surface The source surface.
	 * @param dest The destination rectangle.
	 * @param angle The rotation angle in degrees.
	 */
	static void DrawSurface(SDL_Surface* surface, SDL_Rect& dest, const double angle);
};
