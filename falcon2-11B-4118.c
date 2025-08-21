//Falcon2-11B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the dimensions of the screen
#define WIDTH 600
#define HEIGHT 400

// Define the position and speed of the ball
#define BALL_RADIUS 5
#define BALL_SPEED 10

// Define the size and position of the paddles
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define PADDLE_SPEED 5

// Function to draw the paddles
void drawPaddles() {
    // Draw the left paddle
    printf("   ");
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("#");
    }
    printf("   ");
    
    // Draw the right paddle
    printf("   ");
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("#");
    }
    printf("   ");
}

// Function to draw the ball
void drawBall() {
    // Draw the ball
    for (int i = 0; i < BALL_RADIUS; i++) {
        printf("#");
    }
    printf("   ");
}

// Function to move the ball
void moveBall() {
    // Calculate the new position of the ball
    int newX = BALL_RADIUS * cos(BALL_SPEED);
    int newY = BALL_RADIUS * sin(BALL_SPEED);
    
    // Update the position of the ball
    printf("   ");
    for (int i = 0; i < BALL_RADIUS; i++) {
        printf("#");
    }
    printf("   ");
    
    // Check for collision with the paddles
    if (newY > HEIGHT - BALL_RADIUS && newX < PADDLE_WIDTH) {
        printf("   ");
        for (int i = 0; i < PADDLE_WIDTH; i++) {
            printf("#");
        }
        printf("   ");
    }
    if (newY < BALL_RADIUS && newX > WIDTH - PADDLE_WIDTH) {
        printf("   ");
        for (int i = 0; i < PADDLE_WIDTH; i++) {
            printf("#");
        }
        printf("   ");
    }
}

// Function to move the paddles
void movePaddles() {
    // Move the left paddle
    printf("   ");
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("#");
    }
    printf("   ");
    
    // Move the right paddle
    printf("   ");
    for (int i = 0; i < PADDLE_WIDTH; i++) {
        printf("#");
    }
    printf("   ");
}

// Main function
int main() {
    // Initialize the ball
    int ballX = WIDTH / 2 - BALL_RADIUS;
    int ballY = HEIGHT / 2 - BALL_RADIUS;
    
    // Initialize the paddles
    int paddleX1 = 10;
    int paddleY1 = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    int paddleX2 = WIDTH - PADDLE_WIDTH;
    int paddleY2 = HEIGHT / 2 - PADDLE_HEIGHT / 2;
    
    // Main loop
    while (1) {
        // Draw the background
        printf(" ");
        for (int i = 0; i < WIDTH; i++) {
            printf("#");
        }
        printf(" ");
        
        // Draw the paddles
        drawPaddles();
        
        // Draw the ball
        drawBall();
        
        // Move the ball
        moveBall();
        
        // Move the paddles
        movePaddles();
        
        // Wait for 10 milliseconds
        usleep(1000000);
    }
    
    return 0;
}