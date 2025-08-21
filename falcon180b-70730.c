//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

void drawMaze(int maze[ROWS][COLS]) {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            if(maze[i][j] == 1) {
                printf("  ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(0));
    int maze[ROWS][COLS] = {{0}};
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    drawMaze(maze);
    int playerX = 0, playerY = 0;
    while(1) {
        char input;
        drawMaze(maze);
        printf("Player position: (%d, %d)\n", playerX, playerY);
        printf("Enter your move (w/a/s/d): ");
        scanf(" %c", &input);
        switch(input) {
            case 'w':
                if(playerY > 0 && maze[playerY-1][playerX] == 0) {
                    playerY--;
                }
                break;
            case 'a':
                if(playerX > 0 && maze[playerY][playerX-1] == 0) {
                    playerX--;
                }
                break;
            case's':
                if(playerY < ROWS-1 && maze[playerY+1][playerX] == 0) {
                    playerY++;
                }
                break;
            case 'd':
                if(playerX < COLS-1 && maze[playerY][playerX+1] == 0) {
                    playerX++;
                }
                break;
            default:
                printf("Invalid move\n");
        }
    }
    return 0;
}