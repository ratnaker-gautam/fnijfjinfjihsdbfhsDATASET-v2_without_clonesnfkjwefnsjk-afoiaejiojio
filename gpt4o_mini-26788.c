//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 10
#define SHIP 'A'
#define INVADER 'V'
#define BULLET '|'

char grid[HEIGHT][WIDTH];
int shipPosition;
int invaders[NUM_INVADERS][2]; // x, y coordinates of invaders
int bulletPositionX, bulletPositionY;
int bulletActive;

void initializeGame() {
    shipPosition = WIDTH / 2;
    bulletActive = 0;
    
    // Initialize grid
    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            grid[i][j] = ' ';
    
    // Initialize invaders
    for (int i = 0; i < NUM_INVADERS; ++i) {
        invaders[i][0] = rand() % WIDTH; // x
        invaders[i][1] = rand() % (HEIGHT / 2); // y
    }
}

void draw() {
    system("clear");
    
    for (int i = 0; i < HEIGHT; ++i) {
        for (int j = 0; j < WIDTH; ++j) {
            if (i == HEIGHT - 1 && j == shipPosition)
                grid[i][j] = SHIP; // Draw ship
            else if (i == bulletPositionY && j == bulletPositionX)
                grid[i][j] = BULLET; // Draw bullet
            else
                grid[i][j] = ' '; // Clear space
            
            // Draw invaders
            for (int k = 0; k < NUM_INVADERS; ++k) {
                if (invaders[k][0] == j && invaders[k][1] == i)
                    grid[i][j] = INVADER;
            }
            
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
}

int kbhit() {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    res = read(0, &ch, 1);
    
    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);
    
    if (res == -1)
        return 0;

    return ch;
}

void updateBullet() {
    if (bulletActive) {
        bulletPositionY--;
        if (bulletPositionY < 0) {
            bulletActive = 0;
        } else {
            for (int i = 0; i < NUM_INVADERS; ++i) {
                if (invaders[i][0] == bulletPositionX && invaders[i][1] == bulletPositionY) {
                    // Hit an invader
                    invaders[i][0] = -1; // Remove invader
                    bulletActive = 0; // Reset bullet
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initializeGame();

    while (1) {
        draw();
        usleep(100000);

        int key = kbhit();
        switch (key) {
            case 'a':
                if (shipPosition > 0) shipPosition--;
                break;
            case 'd':
                if (shipPosition < WIDTH - 1) shipPosition++;
                break;
            case ' ':
                if (!bulletActive) {
                    bulletActive = 1;
                    bulletPositionX = shipPosition;
                    bulletPositionY = HEIGHT - 2;
                }
                break;
            case 'q':
                return 0; // Quit the game
        }

        updateBullet();
    }
    return 0;
}