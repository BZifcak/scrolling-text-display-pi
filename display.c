#include <unistd.h>
#include <stdlib.h>
#include "sense.h"
#define WHITE 0xFFFF
#define BLACK 0x0000

void displayLetter(int *sizes, int position);

int main(void) {
    pi_framebuffer_t *fb = getFrameBuffer();
    sense_fb_bitmap_t *bm = fb->bitmap;
    int letterA[][2]= { 
	    {2,2},{3,2},{4,2},{5,2},{6,2},{1,3},{3,3},
	    {1,4},{3,4},{2,5},{3,5},{4,5},{5,5},{6,5}};
    int Asize = sizeof(letterA) / sizeof(letterA[0]);

    int letterB[][2] = {
        {4,1}, {5,1}, {6,1}, {2,2}, {4,2}, {5,2}, {6,2}, 
        {1,3}, {3,3}, {6,3}, {1,4}, {3,4}, {6,4}, {1,5}, 
	{2,5},{3,5}, {4,5}, {5,5}, {6,5}, {1,6}, {2,6}, 
	{3,6},{4,6}, {5,6}, {6,6}};
    int Bsize = sizeof(letterB) / sizeof(letterB[0]);

    int letterC[][2] = {
	    {1,2},{6,2},{1,3},{6,3},{1,4},{6,4},{1,5},
	    {6,5},{2,6},{3,6},{4,6},{5,6}};
    int Csize = sizeof(letterC) / sizeof(letterC[0]);

    int letterD[][2] = {
	    {3,1},{4,1},{5,1},{2,2},{6,2},{1,3},{6,3},
	    {1,4},{6,4},{1,5},{2,5},{3,5},{4,5},{5,5},
	    {6,5},{1,6},{2,6},{3,6},{4,6},{5,6},{6,6}};
    int Dsize = sizeof(letterD) / sizeof(letterC[0]);


    int numPoints = Asize + Bsize + Csize + Dsize;

    int (*display)[2] = malloc(numPoints * sizeof(int[2]));
    for ( int i = 0; i < Asize; i++){	
	display[i][0] = letterA[i][0];
	display[i][1] = letterA[i][1];
    }
    for ( int i = 0; i < Bsize; i++){	
	display[Asize + i][0] = letterB[i][0];
	display[Asize + i][1] = letterB[i][1]-1*8;
    }
    for ( int i = 0; i < Csize; i++){	
	display[Asize + Bsize + i][0] = letterC[i][0];
	display[Asize + Bsize + i][1] = letterC[i][1]-2*8;
    }
    for ( int i = 0; i < Dsize; i++){	
	display[Asize + Bsize + Csize + i][0] = letterD[i][0];
	display[Asize + Bsize + Csize+ i][1] = letterD[i][1]-3*8;
    }
    for (int offset = 0; offset < 100; offset++) {
        // Draw the "B" with the current offset
        for (int i = 0; i < numPoints; i++) {
            int x = (display[i][0]);
            int y = (display[i][1] + offset);
	    if (y >=0){
            	bm->pixel[y][x] = WHITE;
	    }
        }
        
        usleep(250000);         // Pause for 0.5 seconds
        clearFrameBuffer(fb, BLACK); // Clear the screen before the next frame
    }

    freeFrameBuffer(fb);       // Release the framebuffer
    return 0;
}
