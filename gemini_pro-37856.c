//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

//Define the playing field and paddle dimensions
#define WIDTH 80
#define HEIGHT 24
#define PADDLE_WIDTH 3
#define PADDLE_HEIGHT 5

//Declare the game elements
char gameBoard[HEIGHT][WIDTH];
int playerPaddle[PADDLE_HEIGHT];
int aiPaddle[PADDLE_HEIGHT];
int ballX;
int ballY;
int ballDirectionX;
int ballDirectionY;
int playerScore = 0;
int aiScore = 0;

//Initialize the game
void initGame() {
  // Clear the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      gameBoard[i][j] = ' ';
    }
  }

  //Initialize paddles at center
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    playerPaddle[i] = HEIGHT / 2 - 2 + i;
    aiPaddle[i] = HEIGHT / 2 - 2 + i;
  }

  //Randomize ball position and direction
  srand(time(NULL));
  ballX = rand() % WIDTH;
  ballY = rand() % HEIGHT;
  ballDirectionX = rand() % 2 ? 1 : -1;
  ballDirectionY = rand() % 2 ? 1 : -1;
}

//Draw the game
void drawGame() {
  //Display the game board
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      printf("%c", gameBoard[i][j]);
    }
    printf("\n");
  }

  //Display the paddles and ball
  for (int i = 0; i < PADDLE_HEIGHT; i++) {
    gameBoard[playerPaddle[i]][0] = '|';
    gameBoard[aiPaddle[i]][WIDTH - 1] = '|';
  }
  gameBoard[ballY][ballX] = 'O';
}

//Update the ball position and direction
void updateBall() {
  //Move the ball
  ballX += ballDirectionX;
  ballY += ballDirectionY;

  //Handle edge collisions
  if (ballX <= 0 || ballX >= WIDTH - 1) {
    ballDirectionX *= -1;
  }
  if (ballY <= 0 || ballY >= HEIGHT - 1) {
    ballDirectionY *= -1;
  }

  //Handle paddle collisions
  if (ballX == 0 && (ballY >= playerPaddle[0] && ballY <= playerPaddle[PADDLE_HEIGHT - 1])) {
    ballDirectionX *= -1;
  }
  if (ballX == WIDTH - 1 && (ballY >= aiPaddle[0] && ballY <= aiPaddle[PADDLE_HEIGHT - 1])) {
    ballDirectionX *= -1;
  }
}

//Update the AI paddle
void updateAIPaddle() {
  int center = aiPaddle[PADDLE_HEIGHT / 2];
  if (ballY > center) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
      aiPaddle[i]++;
    }
  }
  else if (ballY < center) {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
      aiPaddle[i]--;
    }
  }
}

//Handle player input
void input() {
  char ch;
  ch = getchar();
  if (ch == 'w') {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
      playerPaddle[i]--;
    }
  }
  else if (ch == 's') {
    for (int i = 0; i < PADDLE_HEIGHT; i++) {
      playerPaddle[i]++;
    }
  }
}

//Check for game over
int isGameOver() {
  return playerScore == 5 || aiScore == 5;
}

//Play the game
void playGame() {
  while (!isGameOver()) {
    drawGame();
    input();
    updateAIPaddle();
    updateBall();
    if (ballX == 0 || ballX == WIDTH - 1) {
      if (ballX == 0) {
        aiScore++;
      }
      else {
        playerScore++;
      }
      initGame();
    }
  }
}

int main() {
  initGame();
  playGame();
  printf("Game Over!\nPlayer Score: %d\nAI Score: %d\n", playerScore, aiScore);
  return 0;
}