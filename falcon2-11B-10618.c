//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

int main() {
    int boardWidth = 1000;
    int boardHeight = 1000;
    int ballX = (rand() % boardWidth) + 1;
    int ballY = (rand() % boardHeight) + 1;
    int paddle1X = (rand() % boardWidth) + 1;
    int paddle2X = (rand() % boardWidth) + 1;
    int paddle1Y = (rand() % boardHeight) + 1;
    int paddle2Y = (rand() % boardHeight) + 1;
    
    int ballSpeedX = (rand() % 2) - 1;
    int ballSpeedY = (rand() % 2) - 1;
    int paddle1SpeedX = (rand() % 2) - 1;
    int paddle2SpeedX = (rand() % 2) - 1;
    int paddle1SpeedY = (rand() % 2) - 1;
    int paddle2SpeedY = (rand() % 2) - 1;
    
    int ballDirection = (rand() % 4) + 1;
    int paddle1Direction = (rand() % 4) + 1;
    int paddle2Direction = (rand() % 4) + 1;
    
    int score1 = 0;
    int score2 = 0;
    
    int gameOver = 0;
    
    while (gameOver == 0) {
        // Update Ball
        if (ballX <= 0) {
            ballX = boardWidth;
            ballSpeedX = -ballSpeedX;
        } else if (ballX >= boardWidth) {
            ballX = 0;
            ballSpeedX = -ballSpeedX;
        }
        ballY += ballSpeedY;
        if (ballY <= 0) {
            ballY = boardHeight;
            ballSpeedY = -ballSpeedY;
        } else if (ballY >= boardHeight) {
            ballY = 0;
            ballSpeedY = -ballSpeedY;
        }
        ballX += ballSpeedX;
        
        // Update Paddles
        if (paddle1X <= 0) {
            paddle1X = boardWidth;
        } else if (paddle1X >= boardWidth) {
            paddle1X = 0;
        }
        if (paddle2X <= 0) {
            paddle2X = boardWidth;
        } else if (paddle2X >= boardWidth) {
            paddle2X = 0;
        }
        paddle1Y += paddle1SpeedY;
        if (paddle1Y <= 0) {
            paddle1Y = boardHeight;
        } else if (paddle1Y >= boardHeight) {
            paddle1Y = 0;
        }
        paddle2Y += paddle2SpeedY;
        if (paddle2Y <= 0) {
            paddle2Y = boardHeight;
        } else if (paddle2Y >= boardHeight) {
            paddle2Y = 0;
        }
        
        // Check for Collisions
        if ((ballX >= paddle1X && ballX <= paddle1X + 10) || (ballX + 10 >= paddle1X && ballX + 10 <= paddle1X + 10)) {
            if (ballSpeedX > 0) {
                ballSpeedX = -ballSpeedX;
                ballDirection = 1;
            } else if (ballSpeedX < 0) {
                ballSpeedX = -ballSpeedX;
                ballDirection = 3;
            }
        }
        if ((ballX >= paddle2X && ballX <= paddle2X + 10) || (ballX + 10 >= paddle2X && ballX + 10 <= paddle2X + 10)) {
            if (ballSpeedX > 0) {
                ballSpeedX = -ballSpeedX;
                ballDirection = 2;
            } else if (ballSpeedX < 0) {
                ballSpeedX = -ballSpeedX;
                ballDirection = 3;
            }
        }
        
        // Update Score
        if (ballY <= paddle1Y && ballY >= paddle1Y + 10) {
            score1 += 1;
        }
        if (ballY <= paddle2Y && ballY >= paddle2Y + 10) {
            score2 += 1;
        }
        
        // Check for Game Over
        if (score1 == 10) {
            gameOver = 1;
        }
        if (score2 == 10) {
            gameOver = 1;
        }
    }
    
    // Print Results
    printf("Game Over\n");
    printf("Player 1 Score: %d\n", score1);
    printf("Player 2 Score: %d\n", score2);
    
    return 0;
}