#include "sorting.c"
#include <raylib.h>

int main()
{
	// initial window dimensions
	int width = 800;
	int height = 800;

	// # of numbers
	int len = 10;

	// initializes an array of random numbers of length len
	int* randomNums = genRandNumbers(len);
	// initializes an array of rectangles of length len
	Rect* pRects = malloc(len * sizeof(Rect));

	// puts the desired dimensions of the rectangles in pRects using the numbers in randomNums
	makeRects(randomNums, pRects, len, width, height);

	float fps = (float)len * 10 / 25; // ideal fps

	// sets the target FPS to the speed of the sort
	SetTargetFPS(fps);

	//Initializes the window
	InitWindow(width, height, "Sorting.c");

	// index for which rectangle is being analyzed
	int j = 1; // starts at 1 b/c it looks at the current rect and the one behind it
	pRects[0].col = GREEN; // sets the first rect's color to green
	for (int i = 1; i < len; i++) // sets the rest of the rectangels to white
	{
		pRects[i].col = WHITE;
	}
	
	// loop that keeps the window open until it is told to be closed
	while (!WindowShouldClose())
	{
		// gets the current size of the window
		width = GetScreenWidth();
		height = GetScreenHeight();

		// sets the current rect to green
		if (!IsSorted(randomNums, len))
		{
			pRects[j].col = GREEN;
		}

		// begins the drawing buffer
		BeginDrawing();
		// clears the buffer and puts a background color of DARKGRAY
		ClearBackground(GRAY);

		// draws all of the rectangles in the array pRects
		for (int i = 0; i < len; i++)
		{
			DrawRectangleV(pRects[i].pos, pRects[i].size, pRects[i].col);
			DrawRectangleLines(pRects[i].pos.x, pRects[i].pos.y, pRects[i].size.x, pRects[i].size.y, BLACK);
		}

		// pushes the drawing buffer to the window
		EndDrawing();

		// checks to make sure the randomNums array is not sorted
		if (!IsSorted(randomNums, len))
		{
			// gets the height of the current rect and the one before it
			float n1 = pRects[j].size.y;
			float n2 = pRects[j-1].size.y;

			// if the current rect is smaller than the one before ie
			if (n1<n2)
			{
				// swaps the numbers in the array
				int temp = randomNums[j];
				randomNums[j] = randomNums[j-1];
				randomNums[j-1] = temp;

				// sets the current rect to white
				pRects[j].col = WHITE;
				// sets the current rect to the last one
				j--;
			}
			else // if the current rect is larger than the last one
			{
				j++; // moves onto the next value
			}

			if (j >= len) // sets the index back to the start just incase
			{
				j = 1;
			}

			// updates pRects to reflect randomNums
			makeRects(randomNums, pRects, len, width, height);
		}
		else // if sorted
		{
			if (j < 2*len) // sets the index to a new number that it couldn't reach before
			{
				j = len * 2;
				for (int i = 0; i < len; i++) // sets the color of all of the rects to white
				{
					pRects[i].col = WHITE;
				}
			}
			if (j > len && j < 3* len) // sweeps through the sorted array making all the rects green
			{
				pRects[j - len * 2].col = GREEN;
				j++;
			}
		}
		
		// time between sorts as to make it more clear as to what is happening
		usleep((1 / fps) * 100000); // fps -> seconds per frame * .1 s
	}

	// closes the window
	CloseWindow();

	// frees uo the memory for the two arrays
	free(pRects);
	free(randomNums);

	// idk even know if i need this tbh
	return 0; 
}
