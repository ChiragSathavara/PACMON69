#include <iostream>
#include <array>
#include "Game.h"


Game::Game() : m_Window(nullptr), m_Renderer(nullptr)
{
	bIsRunning = false;
	currentDirection = EDirection::ED_None;
}

Game::~Game()
{
	DestroyGame();
}

void Game::InitGame()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0)
	{
		return;
	}

	//SDL_DisplayMode displaymode;
	//SDL_GetCurrentDisplayMode(0, &displaymode);
	WindWidth = 560;
	WindHeight = 643;

	m_Window = SDL_CreateWindow("G1_GAME_ENGINE", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WindWidth, WindHeight, SDL_WINDOW_BORDERLESS);
	if (m_Window == nullptr) { return; }

	m_Renderer = SDL_CreateRenderer(m_Window, 0, SDL_RENDERER_ACCELERATED);
	if (m_Renderer == nullptr) { return; }

	/* PACMAN SETUP */
	
	m_PacmanSurface = SDL_LoadBMP("./image/pacman.bmp");
	m_PacmanTexture = SDL_CreateTextureFromSurface(m_Renderer,m_PacmanSurface);

	SDL_FreeSurface(m_PacmanSurface);
	
	m_PacmanSourceRect = {16,0,16,16};
	m_PacmanDestRect = {260,100,30,30};
	
	PacmanAngle = 0.0f;
	PacmanFlip = SDL_FLIP_NONE;

	//-----------------------------------------------------------------------

	/* WALL SETUP */
	//food.bmp

	m_WallSurface = SDL_LoadBMP("./image/wall.bmp");
	m_WallTexture = SDL_CreateTextureFromSurface(m_Renderer, m_WallSurface);

	SDL_FreeSurface(m_WallSurface);

	m_PelletsSurface = SDL_LoadBMP("./image/food.bmp");
	m_PelletsTexture = SDL_CreateTextureFromSurface(m_Renderer, m_PelletsSurface);

	SDL_FreeSurface(m_PelletsSurface);

	m_WallSourceRect = { 0,0,8,8 };
	m_WallDestRect = { 0,0,30,30 };



	bIsRunning = true;

}

void Game::ProcessInput()
{
	SDL_Event m_Event;
	while (SDL_PollEvent(&m_Event))
	{
		switch (m_Event.type)
		{
		    case SDL_QUIT:
				bIsRunning = false;
			break;

			case SDL_KEYDOWN:
				if (m_Event.key.keysym.sym == SDLK_ESCAPE)
				{
					bIsRunning = false;
				}
			break;
			
			default:

			break;
		}
	}

	const Uint8* state = SDL_GetKeyboardState(NULL);
	if (state[SDL_SCANCODE_W]) { currentDirection = ED_Up; }
	if (state[SDL_SCANCODE_S]) { currentDirection = ED_Down; }
	if (state[SDL_SCANCODE_A]) { currentDirection = ED_Left; }
	if (state[SDL_SCANCODE_D]) { currentDirection = ED_Right; }

	
}

void Game::UpdateGame()
{


	Uint32 TimeToDelay = static_cast<float>(MIL_SEC_PER_FRAME - (SDL_GetTicks() - MIL_SEC_PREVIOUS_FRAME)); // 
	
	if (TimeToDelay > 0 && TimeToDelay <= MIL_SEC_PER_FRAME)
	{
		SDL_Delay(TimeToDelay);
	}

	Ticks = SDL_GetTicks();
	
	DeltaTime = (Ticks - MIL_SEC_PREVIOUS_FRAME) / 1000.0f;
	
	MIL_SEC_PREVIOUS_FRAME = static_cast<float>(Ticks);

	UpdatePacMan();
}

void Game::RunGameLoop()
{
	while (bIsRunning)
	{
		ProcessInput();
		UpdateGame();
		RenderGame();
	}
}

void Game::UpdatePacMan()
{
	if (currentDirection == ED_Up)
	{
		PacmanAngle = 90;
		PacmanFlip = SDL_FLIP_NONE;

		m_PacmanDestRect.y -= static_cast<int>((Velocity * DeltaTime));
	}
	else if (currentDirection == ED_Down)
	{
		PacmanAngle = 270;
		PacmanFlip = SDL_FLIP_NONE;

		m_PacmanDestRect.y += static_cast<int>((Velocity * DeltaTime));
	}
	else if (currentDirection == ED_Left)
	{
		PacmanAngle = 0;
		PacmanFlip = SDL_FLIP_NONE;

		m_PacmanDestRect.x -= static_cast<int>((Velocity * DeltaTime));
	}
	else if (currentDirection == ED_Right)
	{
		PacmanAngle = 0;
		PacmanFlip = SDL_FLIP_HORIZONTAL;

		m_PacmanDestRect.x += static_cast<int>((Velocity * DeltaTime));
	}

	IsWallDetected();
	
}

void Game::UpdateSpriteAnimation()
{
	/*m_PacmanSourceRect.x = 0 + 32 * pacmanFrame;
	SDL_RenderCopyEx(m_Renderer, m_PacmanTexture, &m_PacmanSourceRect, &m_PacmanDestRect, PacmanAngle, NULL, PacmanFlip);
	pacmanFrame++;
	
	if (pacmanFrame > 2)
	{
		pacmanFrame = 0;
	}*/

	static Uint32 lastAnimTime = 0;
	Uint32 now = SDL_GetTicks();

	if (now - lastAnimTime > 200)
	{
		pacmanFrame++;
		if (pacmanFrame > 2) pacmanFrame = 0;

		lastAnimTime = now;
	}

	// Each frame is 16x16 next to each other:
	// frame 0 = x = 0
	// frame 1 = x = 16
	// frame 2 = x = 32
	m_PacmanSourceRect.x = pacmanFrame * 16;
}

void Game::IsWallDetected()
{
	TPPath();

	int size = 30;

	for (auto& dirWall : AllWallDestRect)
	{
		if (SDL_HasIntersection(&m_PacmanDestRect, &dirWall))
		{
			int overlapright = (m_PacmanDestRect.x + size) - dirWall.x;
			int overlapLeft = (dirWall.x + dirWall.w) - m_PacmanDestRect.x;
			int overlapUp = (dirWall.y + dirWall.h) - m_PacmanDestRect.y;
			int overlapdown = (m_PacmanDestRect.y + size) - dirWall.y;

			int minOverlap = std::min({ overlapright,overlapLeft,overlapUp,overlapdown });

			if (minOverlap == overlapright)
			{
				m_PacmanDestRect.x = dirWall.x - size;
			}
			else if (minOverlap == overlapLeft)
			{
				m_PacmanDestRect.x = dirWall.x + dirWall.w;
			}
			if (minOverlap == overlapdown)
			{
				m_PacmanDestRect.y = dirWall.y - size;
			}
			else if (minOverlap == overlapUp)
			{
				m_PacmanDestRect.y = dirWall.y + dirWall.h;
			}
		}


	}
}

void Game::SetupAndRenderWall()
{
	//Generating BitMap
	int TileMaps[40][35] =
	{
		//10
		{13,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,15,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,7},
		{6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6},
		{6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6},
		{6,0,0,5,0,0,9,11,11,15,11,11,11,11,3,0,0,6,0,0,9,11,11,11,11,15,11,11,3,0,0,5,0,0,6},
		{6,0,0,6,0,0,0,0,0,6,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,6,0,0,0,0,0,6,0,0,6},
	
		
		{6,0,0,6,0,0,0,0,0,6,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,6,0,0,0,0,0,6,0,0,6},
		{6,0,0,10,11,11,7,0,0,2,0,0,9,11,11,11,11,12,11,11,11,11,3,0,0,2,0,0,13,11,11,4,0,0,6},
		{6,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,6},
		{6,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,6},
		
		//Level-TOP-BOTH-BOX---------------------------------------------------------------
		{6,0,0,5,0,0,2,0,0,13,11,11,11,11,11,15,11,11,11,15,11,11,11,11,11,7,0,0,2,0,0,5,0,0,6},
		{6,0,0,6,0,0,0,0,0,6,0,0,0,0,0,6,0,0,0,6,0,0,0,0,0,6,0,0,0,0,0,6,0,0,6},
		{6,0,0,6,0,0,0,0,0,6,0,0,0,0,0,6,0,0,0,6,0,0,0,0,0,6,0,0,0,0,0,6,0,0,6},
		{6,0,0,10,11,11,11,11,11,4,0,0,5,0,0,10,11,11,11,4,0,0,5,0,0,10,11,11,11,11,11,4,0,0,6},
		{6,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,6},
		//---------------------------------------------------------------------------------

    	{6,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,6},
		{10,11,11,11,11,7,0,0,13,11,11,11,12,11,11,11,11,15,11,11,11,11,12,11,11,11,7,0,0,13,11,11,11,11,4},
		{0,0,0,0,0,6,0,0,6,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,6,0,0,6,0,0,0,0,0},
		{0,0,0,0,0,6,0,0,6,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,6,0,0,6,0,0,0,0,0},
		{11,11,11,11,11,4,0,0,6,0,0,13,11,3,0,0,9,16,3,0,0,9,11,7,0,0,6,0,0,10,11,11,11,11,11},


		//---------------Middle-TP-PATH-------------------------------------------------------
		{0,0,0,0,0,0,0,0,6,0,0,6,0,0,0,0,0,6,0,0,0,0,0,6,0,0,6,0,0,0,0,0,0,0,0},
		{0,0,0,0,0,0,0,0,6,0,0,2,0,0,0,0,0,2,0,0,0,0,0,2,0,0,6,0,0,0,0,0,0,0,0},
		//---------------Middle-TP-PATH-------------------------------------------------------
	    
		//
		{11,11,11,11,11,7,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,13,11,11,11,11,11},
		{0,0,0,0,0,6,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,6,0,0,0,0,0},
		{0,0,0,0,0,6,0,0,6,0,0,0,0,0,5,0,0,0,0,0,5,0,0,0,0,0,6,0,0,6,0,0,0,0,0},
		{13,11,11,11,11,4,0,0,10,7,0,0,0,0,6,0,0,0,0,0,6,0,0,0,0,13,4,0,0,10,11,11,11,11,7},
		//
		{6,0,0,0,0,0,0,0,0,6,0,0,9,11,12,11,11,11,11,11,12,11,3,0,0,6,0,0,0,0,0,0,0,0,6},
		{6,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,6},
		
		{6,0,0,9,11,11,11,11,11,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,14,11,11,11,11,11,3,0,0,6},
		{6,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,6},
		{6,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,0,6},
		{14,11,11,3,0,0,5,0,0,6,0,0,9,11,11,11,11,15,11,11,11,11,3,0,0,6,0,0,5,0,0,9,11,11,8},
		
		{6,0,0,0,0,0,6,0,0,6,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,6,0,0,6,0,0,0,0,0,6},
		{6,0,0,0,0,0,6,0,0,6,0,0,0,0,0,0,0,6,0,0,0,0,0,0,0,6,0,0,6,0,0,0,0,0,6},
		
		{6,0,0,5,0,0,6,0,0,10,11,11,11,11,3,0,0,2,0,0,9,11,11,11,11,4,0,0,6,0,0,5,0,0,6},
		{6,0,0,6,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,6,0,0,6},
		{6,0,0,6,0,0,6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6,0,0,6,0,0,6},
	    {6,0,0,2,0,0,10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,4,0,0,2,0,0,6},

		{6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6},
		{6,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,6},
		{10,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,11,4}
		//------------------------------------------------------------------------------------------------
		//BRB--ON CALL----
	};

	const int tileSize = 8;
	const int scaledSize = 16;
	const int tilesPerRow = 4;

	SDL_Rect src;
	SDL_Rect dir;

	for (int row = 0; row < 40; ++row)
	{
		for (int col = 0; col < 35; ++col)
		{
			int tiles = TileMaps[row][col];
			if (tiles != 0)
			{
				int x = ((tiles - 1) % tilesPerRow) * tileSize;
				int y = ((tiles - 1) / tilesPerRow) * tileSize;

				src = { x,y,tileSize ,tileSize };
				dir = { col * scaledSize, row * scaledSize,scaledSize,scaledSize };

				AllWallDestRect.push_back(dir);

				SDL_RenderCopy(m_Renderer, m_WallTexture, &src, &dir);
			}
		}
	}
}


void Game::TPPath()
{
	if (m_PacmanDestRect.x < 0)
	{
		m_PacmanDestRect.x = WindWidth;
	}
	if (m_PacmanDestRect.x > WindWidth)
	{
		m_PacmanDestRect.x = 0;
	}

}

void Game::RenderGame()
{
	SDL_SetRenderDrawColor(m_Renderer, 21, 21, 21, 255);
	SDL_RenderClear(m_Renderer);

	UpdateSpriteAnimation();

	SDL_RenderCopyEx(m_Renderer, m_PacmanTexture, &m_PacmanSourceRect, &m_PacmanDestRect, PacmanAngle, NULL, PacmanFlip);
	
	SetupAndRenderWall();

	SDL_RenderPresent(m_Renderer);
}

void Game::DestroyGame()
{
	SDL_DestroyWindow(m_Window);
	SDL_DestroyRenderer(m_Renderer);
	SDL_DestroyTexture(m_PacmanTexture);
	SDL_DestroyTexture(m_WallTexture);
	SDL_DestroyTexture(m_PelletsTexture);
	SDL_Quit();
}
