//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <ctype.h> // for toupper

// Define the constants
#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 10
#define BALL_SPEED 1

// Declare the function prototypes
void initialiseGame(void);
void drawGame(void);
void processInput(void);
void updateGame(void);

// Declare the global variables
char _board[HEIGHT][WIDTH];
int _paddlePos = WIDTH / 2 - PADDLE_WIDTH / 2;
int _ballX = WIDTH / 2;
int _ballY = HEIGHT - 2;
int _balldX = -1;
int _balldY = -1;
int _score = 0;
int _lives = 3;

int main(void) {
  initialiseGame();
  while (_lives > 0) {
    drawGame();
    processInput();
    updateGame();
  }
  printf("Game over! You scored %d points.\n", _score);
  return 0;
}

void initialiseGame(void) {
  // Initialise the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      _board[i][j] = ' ';
    }
  }

  // Initialise the paddle position
  _paddlePos = WIDTH / 2 - PADDLE_WIDTH / 2;

  // Initialise the ball position and speed
  _ballX = WIDTH / 2;
  _ballY = HEIGHT - 2;
  _balldX = -1;
  _balldY = -1;

  // Initialise the score and lives
  _score = 0;
  _lives = 3;
}

void drawGame(void) {
  // Clear the screen
  system("clear");

  // Draw the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", _board[i][j]);
    }
    printf("\n");
  }

  // Draw the paddle
  for (int i = 0; i < PADDLE_WIDTH; i++) {
    _board[_ballY][_paddlePos + i] = '=';
  }

  // Draw the ball
  _board[_ballY][_ballX] = 'O';

  // Draw the score and lives
  printf("Score: %d\n", _score);
  printf("Lives: %d\n", _lives);
}

void processInput(void) {
  char input = toupper(getchar());
  switch (input) {
    case 'A':
    case 'H':
      _paddlePos--;
      break;
    case 'D':
    case 'L':
      _paddlePos++;
      break;
    case 'Q':
      // Exit the game
      exit(0);
  }
}

void updateGame(void) {
  // Update the ball position
  _ballX += _balldX;
  _ballY += _balldY;

  // Check if the ball has hit the left or right wall
  if (_ballX < 0 || _ballX > WIDTH - 1) {
    _balldX *= -1;
  }

  // Check if the ball has hit the top wall
  if (_ballY < 0) {
    _balldY *= -1;
  }

  // Check if the ball has hit the paddle
  if (_ballY == HEIGHT - 1 && _ballX >= _paddlePos && _ballX <= _paddlePos + PADDLE_WIDTH - 1) {
    _balldY *= -1;
  }

  // Check if the ball has hit the bottom wall
  if (_ballY > HEIGHT - 1) {
    _lives--;
    if (_lives == 0) {
      // Game over
      return;
    }
    // Reset the ball position and speed
    _ballX = WIDTH / 2;
    _ballY = HEIGHT - 2;
    _balldX = -1;
    _balldY = -1;
  }

  // Increment the score
  if (_ballY == 0) {
    _score++;
  }
}