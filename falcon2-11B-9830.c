//Falcon2-11B DATASET v1.0 Category: Breakout Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Constants
#define WIDTH 600
#define HEIGHT 400
#define SPEED 3
#define BALL_RADIUS 20
#define PADDLE_WIDTH 50
#define PADDLE_HEIGHT 200

// Global variables
int paddle_x = WIDTH / 2;
int paddle_y = HEIGHT - PADDLE_HEIGHT;
int ball_x = WIDTH / 2;
int ball_y = HEIGHT / 2;
int score = 0;
int level = 1;
int lives = 3;

// Ball movement
void move_ball() {
  ball_x += SPEED;
  ball_y += SPEED;
  
  // Bounce off walls
  if (ball_x <= BALL_RADIUS || ball_x >= WIDTH - BALL_RADIUS) {
    ball_x = BALL_RADIUS;
    ball_y = BALL_RADIUS;
  }
  if (ball_y <= BALL_RADIUS || ball_y >= HEIGHT - BALL_RADIUS) {
    ball_x = BALL_RADIUS;
    ball_y = HEIGHT - BALL_RADIUS;
  }
}

// Paddle movement
void move_paddle(int dir) {
  if (dir == 1) {
    paddle_y -= SPEED;
  } else {
    paddle_y += SPEED;
  }
  
  // Bounce off walls
  if (paddle_y <= BALL_RADIUS || paddle_y >= HEIGHT - PADDLE_HEIGHT) {
    paddle_y = BALL_RADIUS;
  }
}

// Game loop
int main() {
  srand(time(NULL));
  
  // Draw background
  printf("Breakout Game Clone\n");
  printf("Written by your name\n\n");
  printf("Press any key to start\n");
  getchar();
  
  while (1) {
    // Draw ball
    printf("Ball: (%d, %d)\n", ball_x, ball_y);
    
    // Draw paddle
    printf("Paddle: (%d, %d)\n", paddle_x, paddle_y);
    
    // Draw bricks
    for (int i = 0; i < 10; i++) {
      printf("|");
    }
    printf("\n");
    for (int i = 0; i < 10; i++) {
      printf("-");
    }
    printf("\n");
    for (int i = 0; i < 10; i++) {
      printf("|");
    }
    printf("\n");
    
    // Move ball
    move_ball();
    
    // Move paddle
    int dir = 1; // Right direction by default
    if (ball_x < paddle_x) {
      dir = -1;
    }
    move_paddle(dir);
    
    // Check for collision
    if (ball_x > paddle_x && ball_x < paddle_x + PADDLE_WIDTH && ball_y > paddle_y && ball_y < paddle_y + PADDLE_HEIGHT) {
      ball_x = WIDTH / 2;
      ball_y = HEIGHT / 2;
      score++;
    }
    
    // Check for lives
    if (score >= level * 10) {
      level++;
      score = 0;
    }
    
    // Check for game over
    if (lives == 0) {
      printf("Game over! Press any key to exit\n");
      getchar();
      break;
    }
    
    // Clear screen
    printf("\033c");
    
    // Delay
    sleep(1);
  }
  
  return 0;
}