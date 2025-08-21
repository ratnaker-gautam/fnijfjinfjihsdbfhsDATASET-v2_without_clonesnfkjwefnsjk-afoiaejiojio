//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
    srand(time(NULL));

    int height = 10;
    int width = 10;
    int ballX = 5;
    int ballY = 5;
    int paddleX = 3;
    int paddleY = 8;
    int bricksX = 0;
    int bricksY = 0;

    int bricks[height][width];
    for(int i = 0; i < height; i++) {
        for(int j = 0; j < width; j++) {
            bricks[i][j] = rand() % 2;
        }
    }

    int bricksLeft = height * width;

    int score = 0;

    while(bricksLeft > 0 && score < 100) {
        printf("\nScore: %d\n", score);
        for(int i = 0; i < height; i++) {
            for(int j = 0; j < width; j++) {
                if(bricks[i][j] == 1) {
                    printf("B");
                } else {
                    printf("_");
                }
            }
            printf("\n");
        }
        printf("Ball X: %d\n", ballX);
        printf("Ball Y: %d\n", ballY);
        printf("Paddle X: %d\n", paddleX);
        printf("Paddle Y: %d\n", paddleY);

        printf("\nPress any key to start the game...");
        getchar();

        if(ballY > 0) {
            ballY--;
        } else {
            ballY = height - 1;
            ballX--;
        }
        if(ballY < height - 1) {
            ballY++;
        } else {
            ballY = 0;
            ballX++;
        }

        if(ballX > 0) {
            ballX--;
        } else {
            ballX = width - 1;
            ballY++;
        }
        if(ballX < width - 1) {
            ballX++;
        } else {
            ballX = 0;
            ballY--;
        }

        if(ballX == paddleX && ballY == paddleY) {
            ballX = (rand() % (width - 1)) + 1;
            ballY = (rand() % (height - 1)) + 1;
        }

        if(ballX == bricksX && ballY == bricksY) {
            bricksLeft--;
            score++;
            bricks[ballX][ballY] = 0;
            ballX = (rand() % (width - 1)) + 1;
            ballY = (rand() % (height - 1)) + 1;
        }

        if(ballX == 0 || ballX == width - 1 || ballY == 0 || ballY == height - 1) {
            ballX = (rand() % (width - 1)) + 1;
            ballY = (rand() % (height - 1)) + 1;
        }

        if(bricksLeft == 0) {
            printf("You Win!");
            break;
        }
    }

    return 0;
}