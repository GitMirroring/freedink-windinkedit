#include <wx/wxprec.h>

#ifndef WX_PRECOMP
    #include <wx/wx.h>
#endif
// INCLUDES ///////////////////////////////////////////////



#include "Globals.h"
#include "GraphicsManager.h"
#include "Colors.h"
#include "Engine.h"

// DEFINES ////////////////////////////////////////////////

// MACROS /////////////////////////////////////////////////

// TYPES //////////////////////////////////////////////////

// PROTOTYPES /////////////////////////////////////////////

// GLOBALS ////////////////////////////////////////////////

GraphicsManager::GraphicsManager()
{
	videoMemoryUsed = 0;
	videoCardOnlyMemory = false;

	head = new GRAPHICQUE;
	tail = new GRAPHICQUE;

	head->next = tail;
	tail->prev = head;	
}

GraphicsManager::~GraphicsManager()
{
	empty();

	if (head)
	{
		delete head;
		head = NULL;
	}

	if (tail)
	{
		delete tail;
		tail = NULL;
	}
}

void GraphicsManager::empty()
{
	// if empty has already been called exit
	if (head == NULL || tail == NULL)
		return;

	if (head->next != tail)
	{
		GRAPHICQUE* temp = head->next->next;

		while (temp != tail)
		{
			delete temp->prev;

			temp = temp->next;
		}
		delete temp->prev;
	}

	head->next = tail;
	tail->prev = head;
}

SDL_Surface* GraphicsManager::allocateSurface(int width, int height)
{
  SDL_Surface *tmp = SDL_CreateRGBSurface(SDL_SWSURFACE,
					  width, height, 24,
					  0, 0, 0, 0);
  SDL_Surface *retval = SDL_DisplayFormat(tmp);
  free(tmp);
  
  if (retval != NULL)
    // Note: what about pitch / memory alignment?
    videoMemoryUsed += width * height * colorformat;
  return retval;
}

GRAPHICQUE* GraphicsManager::addGraphic(SDL_Surface** surface)
{
	// fill in the new graphic que structure
	GRAPHICQUE* temp = new GRAPHICQUE;
	temp->surface = surface;

	temp->prev = tail->prev;

	// set the old tails next to the new soon to be tail
	tail->prev->next = temp;

	// tail->prev should now equal the latest entry
	tail->prev = temp;
	temp->next = tail;

	return temp;
}

bool GraphicsManager::moveLocation(GRAPHICQUE* location)
{
	// delete old references
	location->prev->next = location->next;
	location->next->prev = location->prev;

	// create new references
	location->prev = tail->prev;
	location->next = tail;

	// set the old tails next to the new soon to be tail
	tail->prev->next = location;

	// tail should now equal the latest entry
	tail->prev = location;

	return true;
}

// removes a graphic from the head of the list
bool GraphicsManager::removeGraphic()
{
	if (head->next == tail)
		return false;

	SDL_Surface** surface = head->next->surface;

	if (*surface)
	{
	  videoMemoryUsed -= colorformat * (*surface)->w * (*surface)->h;

		SDL_FreeSurface(*surface);
		*surface = NULL;
	}

	GRAPHICQUE* temp = head->next->next;

	temp->prev = head;

	// delete old graphic record
	delete head->next;

	head->next = temp;

	return true;
}

// removes all graphics that reside in video memory
bool GraphicsManager::removeAllVideoMemGraphics()
{
	GRAPHICQUE* temp = head->next;
	GRAPHICQUE* temp2;

	SDL_Surface** surface;

	while (temp != tail)
	{
		temp2 = temp->next;
		surface = temp->surface;

		if (*surface)
			{
				videoMemoryUsed -= colorformat * (*surface)->w * (*surface)->h;
				SDL_FreeSurface(*surface);
				*surface = NULL;
			}
		
		// delete old references
		temp->prev->next = temp->next;
		temp->next->prev = temp->prev;
		
		delete temp;

		temp = temp2;
	}

	return true;
}

bool GraphicsManager::removeGraphics(int amount)
{
	if (!videoCardOnlyMemory)
		{
			int target_memory = videoMemoryUsed - amount;
			
			if (target_memory < 0)
				target_memory = 0;	// ERROR
			
			while (target_memory < videoMemoryUsed)
				{
					if (removeGraphic() == false)
						return false;
				}
			return true;
		}
	else
		{
			
// TODO: code used to check the total available video memory -
// there's no such thing in SDL, and apparently this is only
// available in DX7.
// 	int total_video_memory; 
// 	int free_video_memory; 

// 	int begin_memory = free_video_memory;

// 	while (free_video_memory < begin_memory + amount)
// 	{
// 		if (removeGraphic() == false)
// 			return false;
// 		hr = lpdd7->GetAvailableVidMem(&ddsCaps2, &total_video_memory, &free_video_memory);
// 	}

			return true;
		}
}

bool GraphicsManager::checkMemory()
{
	if (!videoCardOnlyMemory)
	{
		if (videoMemoryUsed > 16000000)
		{
			if (removeGraphics(videoMemoryUsed - 16000000) == false)
				return false;
		}
	}
	return true;
}
