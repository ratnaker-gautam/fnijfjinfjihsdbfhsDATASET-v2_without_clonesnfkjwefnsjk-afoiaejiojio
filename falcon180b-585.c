//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    
    int x, y, speedX, speedY, direction;
    int width, height;
    int obstacleX, obstacleY;
    int score = 0;
    int gameOver = 0;
    
    srand(time(NULL));
    width = rand() % 100 + 1;
    height = rand() % 100 + 1;
    
    int maze[height][width];
    
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    
    int playerX = 0;
    int playerY = 0;
    
    while (!gameOver) {
        system("clear");
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (maze[i][j] == 0) {
                    printf("  ");
                } else {
                    printf("# ");
                }
            }
            printf("\n");
        }
        printf("Score: %d\n", score);
        printf("Press w, a, s, d to move.\n");
        fflush(stdout);
        
        char input = getchar();
        
        switch (input) {
            case 'w':
                if (playerY > 0 && maze[playerY - 1][playerX] == 0) {
                    playerY--;
                }
                break;
            case 'a':
                if (playerX > 0 && maze[playerY][playerX - 1] == 0) {
                    playerX--;
                }
                break;
            case's':
                if (playerY < height - 1 && maze[playerY + 1][playerX] == 0) {
                    playerY++;
                }
                break;
            case 'd':
                if (playerX < width - 1 && maze[playerY][playerX + 1] == 0) {
                    playerX++;
                }
                break;
            default:
                break;
        }
        
        for (int i = 0; i < height; i++) {
            for (int j = 0; j < width; j++) {
                if (maze[i][j] == 0) {
                    if (i == playerY && j == playerX) {
                        printf("@ ");
                    } else {
                        printf("  ");
                    }
                } else {
                    printf("# ");
                }
            }
            printf("\n");
        }
        
        if (playerX == width - 1 && playerY == height - 1) {
            gameOver = 1;
            printf("You win!\n");
        } else if (maze[playerY][playerX] == 1) {
            gameOver = 1;
            printf("Game over.\n");
        }
    }
    
    return 0;
}