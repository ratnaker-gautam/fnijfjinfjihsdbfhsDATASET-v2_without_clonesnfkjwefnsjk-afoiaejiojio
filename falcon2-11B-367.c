//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    
    int paddleX = 50;
    int paddleY = 20;
    int ballX = 200;
    int ballY = 200;
    int paddleVel = 2;
    int ballVel = 4;
    
    int score1 = 0;
    int score2 = 0;
    
    char player1[2] = {1, 0};
    char player2[2] = {0, 0};
    
    int width = 500;
    int height = 400;
    
    int paddleWidth = 10;
    int paddleHeight = 80;
    
    int ballRadius = 5;
    
    while (1) {
        printf("\n%s\n", player1);
        printf("Score: %d\n", score1);
        printf("-------------\n");
        
        printf("Score: %d\n", score2);
        printf("-------------\n");
        
        printf("\n");
        
        // Draw paddles
        printf("Paddle 1: (x=%d, y=%d)\n", paddleX, paddleY);
        printf("Paddle 2: (x=%d, y=%d)\n", paddleX + paddleWidth, paddleY + paddleHeight);
        
        // Draw ball
        printf("Ball: (x=%d, y=%d)\n", ballX, ballY);
        
        // Move paddles
        paddleX += paddleVel;
        if (paddleX < 0) paddleX = 0;
        if (paddleX > width - paddleWidth) paddleX = width - paddleWidth;
        
        // Move ball
        ballX += ballVel;
        if (ballX < ballRadius) ballX = ballRadius;
        if (ballX > width - ballRadius) ballX = width - ballRadius;
        ballY += ballVel;
        if (ballY < ballRadius) ballY = ballRadius;
        if (ballY > height - ballRadius) ballY = height - ballRadius;
        
        // Check for collision with paddles
        if (ballX >= paddleX && ballX <= paddleX + paddleWidth && ballY >= paddleY && ballY <= paddleY + paddleHeight) {
            ballVel = -ballVel;
            printf("BALL HIT PADDLE\n");
        }
        
        // Check for collision with walls
        if (ballX < ballRadius || ballX > width - ballRadius || ballY < ballRadius || ballY > height - ballRadius) {
            ballVel = -ballVel;
            printf("BALL HIT WALL\n");
        }
        
        // Check for score
        if (ballY <= ballRadius && player1[0] == 1) {
            score1++;
            printf("Player 1 scored!\n");
            player1[0] = 0;
        }
        if (ballY >= height - ballRadius && player2[0] == 1) {
            score2++;
            printf("Player 2 scored!\n");
            player2[0] = 0;
        }
        
        // Check for win
        if (score1 == 3) {
            printf("Player 1 wins!\n");
            break;
        }
        if (score2 == 3) {
            printf("Player 2 wins!\n");
            break;
        }
        
        // Update ball position
        ballX += ballVel;
        ballY += ballVel;
        
        // Sleep for 10 milliseconds to create smooth animation
        sleep(10);
    }
    
    return 0;
}