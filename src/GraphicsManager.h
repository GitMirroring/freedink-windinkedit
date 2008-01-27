#ifndef _GRAPHICS_MANAGER_H_
#define _GRAPHICS_MANAGER_H_

#include "Globals.h"
#include "SDL.h"
#include "rect.h"

struct GRAPHICQUE
{
	GRAPHICQUE* next;
	GRAPHICQUE* prev;
	SDL_Surface** surface;
};

class GraphicsManager
{
public:
	GraphicsManager();
	~GraphicsManager();

	GRAPHICQUE* addGraphic(SDL_Surface** surface);
	bool moveLocation(GRAPHICQUE* location);
	bool removeAllVideoMemGraphics();
	bool removeGraphics(int amount);
	SDL_Surface *allocateSurface(int width, int height);
	bool checkMemory();
	void empty();

	bool videoCardOnlyMemory;	

private:
	bool removeGraphic();
	int videoMemoryUsed;

	GRAPHICQUE* head;
	GRAPHICQUE* tail;
};

#endif
