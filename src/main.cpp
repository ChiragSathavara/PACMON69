#include <iostream>
#include "Game/Game.h"

using namespace std;

int main(int agrc,char*agrv[])
{
	cout << "Hello World" << endl;
    
	Game G1;
	G1.InitGame();
	G1.RunGameLoop();

	return 0;
}