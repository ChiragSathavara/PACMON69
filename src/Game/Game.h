#pragma once
#include "SDL2/include/SDL.h"
#include <vector>

//DeltaTime Implementation

const int FPS = 60;
const auto MIL_SEC_PER_FRAME = 1000.0f / FPS; //MIL_SEC_PER_FRAME :- 16.67 MIL SECS


class Game
{
public:
	Game();
	~Game();

	void InitGame();
	void ProcessInput();
	void UpdateGame();
	void RunGameLoop();
	void RenderGame();
	void DestroyGame();

	float MIL_SEC_PREVIOUS_FRAME = 0;
	Uint32 Ticks;
	float DeltaTime = 0.0f;

private:

	enum EDirection {
		ED_Up,
		ED_Down,
		ED_Right,
		ED_Left,
		ED_None
	};
	

	

	EDirection currentDirection;
	EDirection nextDirection;

	SDL_Window* m_Window;
	SDL_Renderer* m_Renderer;

	float PacmanAngle;
	SDL_RendererFlip PacmanFlip;

	float Velocity = 150;

	bool PlayerCollideWithWall;

	SDL_Surface* m_PacmanSurface;
	SDL_Texture* m_PacmanTexture;
	SDL_Rect     m_PacmanSourceRect;
	SDL_Rect     m_PacmanDestRect;

	SDL_Surface* m_WallSurface;
	SDL_Texture* m_WallTexture;

	SDL_Surface* m_PelletsSurface;
	SDL_Texture* m_PelletsTexture;

	SDL_Rect     m_WallSourceRect;
	SDL_Rect     m_WallDestRect;



	int WindHeight;
	int WindWidth;

	bool bIsRunning;


	int pacmanFrame = 0;       
	float animationTimer = 0.0f;
	float animationSpeed = 100;


	std::vector<SDL_Rect>AllWallDestRect;

	void UpdatePacMan();
	void IsWallDetected();

	void SetupAndRenderWall();
	

	void TPPath();

	//Sprite Animation

	void UpdateSpriteAnimation();
};

