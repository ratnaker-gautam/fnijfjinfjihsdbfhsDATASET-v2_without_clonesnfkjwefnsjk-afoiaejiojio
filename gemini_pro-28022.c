//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

// Ball and paddle positions
int ballX = WIDTH / 2;
int ballY = HEIGHT / 2;
int paddleX = WIDTH / 2;

// Ball direction
int ballDirX = 1;
int ballDirY = 1;

// Brick positions
int bricks[HEIGHT][WIDTH];

// Game state
int gameState = 0; // 0 = running, 1 = win, 2 = lose

// Score
int score = 0;

// Function to initialize the game
void initGame() {
  // Initialize brick positions
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      bricks[i][j] = 1;
    }
  }

  // Randomize ball direction
  srand(time(NULL));
  ballDirX = rand() % 2 == 0 ? 1 : -1;
  ballDirY = rand() % 2 == 0 ? 1 : -1;
}

// Function to draw the game
void drawGame() {
  // Clear the screen
  printf("\033[2J");

  // Draw the top border
  printf("+");
  for (int i = 0; i < WIDTH; i++) {
    printf("-");
  }
  printf("+\n");

  // Draw the bricks
  for (int i = 0; i < HEIGHT; i++) {
    printf("|");
    for (int j = 0; j < WIDTH; j++) {
      if (bricks[i][j] == 1) {
        printf("=");
      } else {
        printf(" ");
      }
    }
    printf("|\n");
  }

  // Draw the paddle
  printf("+");
  for (int i = 0; i < WIDTH; i++) {
    if (i == paddleX) {
      printf("=");
    } else {
      printf(" ");
    }
  }
  printf("+\n");

  // Draw the ball
  printf("| ");
  if (ballX == paddleX && ballY == HEIGHT - 1) {
    printf("O");
  } else {
    printf(" ");
  }
  printf(" |\n");

  // Draw the bottom border
  printf("+");
  for (int i = 0; i < WIDTH; i++) {
    printf("-");
  }
  printf("+\n");

  // Draw the score
  printf("Score: %d\n", score);
}

// Function to update the game
void updateGame() {
  // Update ball position
  ballX += ballDirX;
  ballY += ballDirY;

  // Check for collision with left or right wall
  if (ballX <= 0 || ballX >= WIDTH - 1) {
    ballDirX *= -1;
  }

  // Check for collision with top wall
  if (ballY <= 0) {
    ballDirY *= -1;
  }

  // Check for collision with bottom wall
  if (ballY >= HEIGHT) {
    gameState = 2;
  }

  // Check for collision with paddle
  if (ballX == paddleX && ballY == HEIGHT - 1) {
    ballDirY *= -1;
  }

  // Check for collision with bricks
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (bricks[i][j] == 1 && ballX == j && ballY == i) {
        bricks[i][j] = 0;
        ballDirY *= -1;
        score++;
      }
    }
  }

  // Check for win condition
  if (score == HEIGHT * WIDTH) {
    gameState = 1;
  }
}

// Function to handle user input
void handleInput() {
  // Get arrow key input
  char c = getchar();
  switch (c) {
    case 'a':
      paddleX--;
      break;
    case 'd':
      paddleX++;
      break;
    case 'q':
      exit(0);
      break;
  }
}

// Main game loop
int main() {
  // Initialize the game
  initGame();

  // Main game loop
  while (gameState == 0) {
    // Draw the game
    drawGame();

    // Update the game
    updateGame();

    // Handle user input
    handleInput();
  }

  // End the game
  if (gameState == 1) {
    printf("You win!");
  } else if (gameState == 2) {
    printf("You lose!");
  }

  return 0;
}