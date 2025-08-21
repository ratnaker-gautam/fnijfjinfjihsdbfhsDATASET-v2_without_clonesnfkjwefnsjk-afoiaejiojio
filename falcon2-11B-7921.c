//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Game initialization
    int screenWidth = 640;
    int screenHeight = 480;
    int ballX = (screenWidth / 2);
    int ballY = (screenHeight / 2);
    int ballRadius = 8;
    int paddleWidth = 40;
    int paddleHeight = 10;
    int paddleX = (screenWidth - paddleWidth) / 2;
    int paddleY = screenHeight - paddleHeight - 10;
    int paddleSpeed = 10;
    int ballSpeedX = (2 * (int) rand() / RAND_MAX) - 1;
    int ballSpeedY = (2 * (int) rand() / RAND_MAX) - 1;
    int score = 0;
    int highScore = 0;
    
    // Game loop
    while (1) {
        // Handle user input
        int key = getch();
        if (key == 'q') break;
        if (key == 'w') paddleY += paddleSpeed;
        if (key =='s') paddleY -= paddleSpeed;
        
        // Update paddle position
        if (paddleY < 0) paddleY = 0;
        if (paddleY + paddleHeight > screenHeight) paddleY = screenHeight - paddleHeight - 10;
        
        // Update ball position and speed
        ballX += ballSpeedX;
        ballY += ballSpeedY;
        if (ballX < 0 || ballX > screenWidth - ballRadius) {
            ballSpeedX *= -1;
        }
        if (ballY < 0 || ballY > screenHeight - ballRadius) {
            ballSpeedY *= -1;
        }
        
        // Check for collision with paddle
        if (sqrt(pow(ballX - paddleX, 2) + pow(ballY - paddleY, 2)) <= ballRadius + paddleWidth / 2) {
            ballSpeedY *= -1;
        }
        
        // Check for collision with walls
        if (ballY + ballRadius > screenHeight || ballY < 0) {
            ballSpeedY *= -1;
        }
        if (ballX + ballRadius > screenWidth || ballX < 0) {
            ballSpeedX *= -1;
        }
        
        // Update ball position
        ballX = (screenWidth / 2) + ballRadius;
        ballY = (screenHeight / 2) + ballRadius;
        
        // Check for ball collision with bricks
        int brickX = (int) (ballX - ballSpeedX);
        int brickY = (int) (ballY - ballSpeedY);
        int brickRadius = 10;
        if (brickX >= 0 && brickX < screenWidth && brickY >= 0 && brickY < screenHeight) {
            if (sqrt(pow(brickX - ballX, 2) + pow(brickY - ballY, 2)) <= ballRadius + brickRadius) {
                ballSpeedX = (2 * (int) rand() / RAND_MAX) - 1;
                ballSpeedY = (2 * (int) rand() / RAND_MAX) - 1;
                score++;
                if (score > highScore) {
                    highScore = score;
                }
                printf("Score: %d\nHigh Score: %d\n", score, highScore);
            }
        }
        
        // Update brick positions
        for (int i = 0; i < 20; i++) {
            int brickX = (int) (i * 10 + screenWidth / 2) - 5;
            int brickY = (int) (i * 10 + screenHeight / 2) - 5;
            if (brickX < 0 || brickX > screenWidth || brickY < 0 || brickY > screenHeight) {
                brickX = (int) (i * 10 + screenWidth / 2) - 5;
                brickY = (int) (i * 10 + screenHeight / 2) - 5;
            }
            brickX += 1;
            brickY += 1;
            if (brickX > screenWidth || brickY > screenHeight) {
                brickX = (int) (i * 10 + screenWidth / 2) - 5;
                brickY = (int) (i * 10 + screenHeight / 2) - 5;
            }
        }
        
        // Draw the game screen
        for (int i = 0; i < screenHeight; i++) {
            for (int j = 0; j < screenWidth; j++) {
                if (i == ballY && j == ballX) {
                    printf("*");
                } else if (i >= 0 && i < screenHeight && j >= 0 && j < screenWidth &&!(i == ballY && j == ballX)) {
                    printf(" ");
                } else {
                    printf("#");
                }
            }
            printf("\n");
        }
        printf("Ball: (%d, %d)\nPaddle: (%d, %d)\nScore: %d\n", ballX, ballY, paddleX, paddleY, score);
        printf("Press any key to continue...");
        scanf("%c", &key);
    }
    return 0;
}