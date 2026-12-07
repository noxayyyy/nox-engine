/**
 * @file Animator.h
 * @brief Defines a state-machine-based animation component for entities.
 */

#include "Constants.h"
#include "TextureManager.h"
#include "Transform.h"
#include <SDL2/SDL_surface.h>
#include <memory>
#include <unordered_map>
#include <vector>

/**
 * @brief Manages sprite sheet animations and transitions between them using a state machine.
 * @details Pre-computes 4 cardinal rotations per frame as `SDL_Surface`s and uses an adjacency
 * matrix to define transitions (`Edge`s) between animations based on boolean conditions.
 */
struct Animator : public Component {
public:
	/**
	 * @brief Holds pre-rotated `SDL_Surface` frames for a single animation across all 4 cardinal
	 * angles (`DEG_0`, `DEG_90`, `DEG_180`, `DEG_270`).
	 */
	struct AnimFrame {
		std::vector<SDL_Surface*> rot[4];

		/**
		 * @brief Frees all pre-rotated `SDL_Surface` frames.
		 */
		void clean() {
			for (int i = 0; i < 4; i++) {
				for (auto* s : rot[i]) {
					if (!s) continue;
					SDL_FreeSurface(s);
				}
				rot[i].clear();
			}
		}
	};

	/**
	 * @brief Represents a single, self-contained animation sequence.
	 */
	struct Animation {

		const std::string id; ///< Unique identifier for the animation.
		int frames;           ///< The number of frames in the sprite sheet.
		AnimFrame anim_frame; ///< Pre-rotated surfaces for each animation frame.
		int speed;            ///< The delay in milliseconds between frames.
		bool loop;            ///< Whether the animation should loop upon completion.
		bool reversible;      ///< If true, the animation plays forwards then backwards.

		Animation();
		/**
		 * @brief Constructs an Animation with a given ID.
		 * @param id The unique identifier for this animation.
		 */
		Animation(const std::string id);
		/**
		 * @brief Constructs and initializes a complete Animation object.
		 * @param id The unique identifier for this animation.
		 * @param rect Dimensions (width, height) and vertical offset of a single frame.
		 * @param texPath The file path to the horizontal sprite sheet image.
		 * @param speed The delay in milliseconds between frames.
		 * @param isLooping Whether the animation should loop.
		 * @param isReversible Whether the animation should play in reverse after finishing.
		 */
		Animation(
			const std::string id, SDL_Rect rect, const char* texPath,
			int speed = DEFAULT_ANIMATION_SPEED, bool isLooping = true, bool isReversible = false
		);

		/**
		 * @brief Slices a sprite sheet into frames and pre-rotates each frame in 4 directions.
		 * @param path File path to the sprite sheet image.
		 * @param rect Frame dimensions (`w`, `h`) and vertical source offset (`y`).
		 * @return An AnimFrame populated with pre-rotated surfaces.
		 */
		Animator::AnimFrame LoadFrame(const char* path, SDL_Rect rect);

		~Animation();
	};

	/**
	 * @brief Defines a transition edge between two animations in the state machine.
	 */
	struct Edge {
		std::vector<std::shared_ptr<bool>> conditions; ///< A list of conditions that must all be
													   ///< true for this edge to be traversed.

		Edge();
		/**
		 * @brief Constructs an Edge with a set of transition conditions.
		 * @param conditions A vector of shared pointers to booleans.
		 */
		Edge(std::vector<std::shared_ptr<bool>> conditions);
		~Edge();

		/**
		 * @brief Checks if all conditions for traversing this edge are met.
		 * @return True if the transition can occur, false otherwise.
		 */
		bool canTraverse() const;
	};

	Animator();
	~Animator();

	/**
	 * @brief Initializes the Animator component by acquiring the entity's Transform and creating
	 * the default `ANIM_ENTRY` animation state.
	 */
	void init() override;
	/**
	 * @brief Updates the current animation state, checking for transitions and advancing the frame.
	 */
	void update() override;
	/**
	 * @brief Draws the pre-rotated surface for the current frame and Transform angle.
	 */
	void draw() override;

	/**
	 * @brief Adds a new animation state to the animator's state machine.
	 * @param id The unique identifier for the new animation.
	 * @param texPath The file path to the sprite sheet image.
	 * @param speed The delay in milliseconds between frames.
	 * @param isLooping Whether the animation should loop.
	 * @param isReversible Whether the animation should play in reverse after finishing.
	 */
	void addAnimation(
		const std::string id, const char* texPath, int speed = DEFAULT_ANIMATION_SPEED,
		const bool isLooping = true, const bool isReversible = false
	);
	/**
	 * @brief Defines a conditional transition between two animations.
	 * @param idFrom The ID of the source animation state.
	 * @param idTo The ID of the destination animation state.
	 * @param conditions A vector of pointers to booleans that must be true to transition.
	 */
	void addEdge(
		const std::string idFrom, const std::string idTo,
		std::vector<std::shared_ptr<bool>> conditions
	);
	/**
	 * @brief Gets the ID of the currently playing animation.
	 * @return A string representing the ID of the current animation.
	 */
	std::string getCurrAnimID();

private:
	std::shared_ptr<Animation> currentAnimation;
	SDL_Rect frameRect;
	SDL_Rect destRect;
	Transform* transform;

	std::unordered_map<std::string, std::shared_ptr<Animation>> animations;
	std::unordered_map<std::string, std::unordered_map<std::string, Edge>> adjMatrix;
};
