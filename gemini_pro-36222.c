//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define WIDTH  640
#define HEIGHT 480
#define BRICKS 64

char m[HEIGHT/8][WIDTH/8];  // Map
int  b[BRICKS][4];         // Bricks
int  x=WIDTH/2,y=HEIGHT-8; // Ball
int  dx=1,dy=-1;          // Ball direction
int  score;                // Score

void init() {
    // Initialize map
    for (int i=0; i<HEIGHT/8; i++) {
        for (int j=0; j<WIDTH/8; j++) {
            m[i][j]=' ';
        }
    }
    // Initialize bricks
    for (int i=0; i<BRICKS; i++) {
        b[i][0]=rand()%WIDTH;
        b[i][1]=rand()%HEIGHT;
        b[i][2]=8;
        b[i][3]=2;
    }
    // Initialize ball
    x=WIDTH/2;
    y=HEIGHT-8;
    dx=1;
    dy=-1;
    // Initialize score
    score=0;
}

void draw() {
    // Draw map
    for (int i=0; i<HEIGHT/8; i++) {
        for (int j=0; j<WIDTH/8; j++) {
            putchar(m[i][j]);
        }
        putchar('\n');
    }
    // Draw bricks
    for (int i=0; i<BRICKS; i++) {
        for (int j=0; j<b[i][2]; j++) {
            for (int k=0; k<b[i][3]; k++) {
                m[b[i][1]/8+j][b[i][0]/8+k]=219;
            }
        }
    }
    // Draw ball
    m[y/8][x/8]=254;
}

void update() {
    // Update ball position
    x+=dx;
    y+=dy;
    // Check for collisions
    if (x<0||x>=WIDTH) {
        dx=-dx;
    }
    if (y<0) {
        dy=-dy;
    }
    if (y>=HEIGHT) {
        init();
    }
    // Check for brick collisions
    for (int i=0; i<BRICKS; i++) {
        if (x>=b[i][0]&&x<b[i][0]+b[i][2]&&y>=b[i][1]&&y<b[i][1]+b[i][3]) {
            dy=-dy;
            score++;
            b[i][0]=-1;
            b[i][1]=-1;
        }
    }
}

void main() {
    init();
    while (1) {
        draw();
        update();
        usleep(10000);
    }
}