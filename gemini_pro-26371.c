//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen size
#define WIDTH 70
#define HEIGHT 25

// Player and ball positions
int playerX = 10;
int playerY = 10;
int ballX = 35;
int ballY = 12;
int ballVX = -1;
int ballVY = 1;

// AI opponent
int aiX = WIDTH - 10;
int aiY = 10;
int aiVY = 1;

// Score
int playerScore = 0;
int aiScore = 0;

// Game state
enum GameState { PLAYING, PLAYER_WIN, AI_WIN };
enum GameState gameState = PLAYING;

void draw() {
  // Clear screen
  system("clear");

  // Draw border
  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");

  for (int i = 1; i < HEIGHT - 1; i++) {
    printf("#");
    for (int j = 1; j < WIDTH - 1; j++) {
      if (j == playerX && i == playerY) {
        printf("O");
      } else if (j == aiX && i == aiY) {
        printf("O");
      } else if (j == ballX && i == ballY) {
        printf("o");
      } else {
        printf(" ");
      }
    }
    printf("#\n");
  }

  for (int i = 0; i < WIDTH; i++) {
    printf("#");
  }
  printf("\n");

  // Display score
  printf("Player: %d  AI: %d\n", playerScore, aiScore);
}

void update() {
  // Move ball
  ballX += ballVX;
  ballY += ballVY;

  // Check if ball hit player or AI
  if (ballX == playerX && ballY >= playerY - 1 && ballY <= playerY + 1) {
    ballVX = 1;
    ballVY = rand() % 3 - 1;
  } else if (ballX == aiX && ballY >= aiY - 1 && ballY <= aiY + 1) {
    ballVX = -1;
    ballVY = rand() % 3 - 1;
  }

  // Check if ball hit left or right wall
  if (ballX == 0 || ballX == WIDTH - 1) {
    ballVX = -ballVX;
  }

  // Check if ball hit top or bottom wall
  if (ballY == 0 || ballY == HEIGHT - 1) {
    ballVY = -ballVY;
  }

  // Move AI opponent
  if (aiY < ballY) {
    aiY += aiVY;
  } else if (aiY > ballY) {
    aiY -= aiVY;
  }

  // Check if player or AI won
  if (ballX == 0) {
    aiScore++;
    gameState = AI_WIN;
  } else if (ballX == WIDTH - 1) {
    playerScore++;
    gameState = PLAYER_WIN;
  }
}

int main() {
  // Initialize random seed
  srand(time(0));

  // Main game loop
  while (gameState == PLAYING) {
    draw();
    update();

    // Get player input
    char input = getchar();
    if (input == 'w' && playerY > 1) {
      playerY--;
    } else if (input == 's' && playerY < HEIGHT - 2) {
      playerY++;
    }
  }

  // Display game over message
  if (gameState == PLAYER_WIN) {
    printf("Player wins!\n");
  } else if (gameState == AI_WIN) {
    printf("AI wins!\n");
  }

  return 0;
}