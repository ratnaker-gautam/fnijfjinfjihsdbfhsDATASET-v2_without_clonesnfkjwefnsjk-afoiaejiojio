//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 100
#define HEIGHT 24

#define LEFT 'a'
#define RIGHT 'd'
#define UP 'w'
#define DOWN 's'

#define P1_X 2
#define P1_Y (HEIGHT / 2)
#define P2_X (WIDTH - 3)
#define P2_Y (HEIGHT / 2)
#define BALL_X (WIDTH / 2)
#define BALL_Y (HEIGHT / 2)

int main() {
  srand(time(NULL));

  char player1_input = 0;
  char player2_input = 0;

  int ball_x = BALL_X;
  int ball_y = BALL_Y;
  int ball_dx = 1;
  int ball_dy = 1;

  int player1_x = P1_X;
  int player1_y = P1_Y;

  int player2_x = P2_X;
  int player2_y = P2_Y;

  int score1 = 0;
  int score2 = 0;

  while (1) {
    system("clear");

    // Draw the game board
    for (int y = 0; y < HEIGHT; y++) {
      for (int x = 0; x < WIDTH; x++) {
        if (x == 0 || x == (WIDTH - 1) || y == 0 || y == (HEIGHT - 1)) {
          printf("#");
        } else if (x == player1_x && y == player1_y) {
          printf("|");
        } else if (x == player2_x && y == player2_y) {
          printf("|");
        } else if (x == ball_x && y == ball_y) {
          printf("O");
        } else {
          printf(" ");
        }
      }
      printf("\n");
    }

    // Print the scores
    printf("Player 1: %d\n", score1);
    printf("Player 2: %d\n", score2);

    // Get the player input
    printf("Player 1: ");
    player1_input = getchar();
    getchar();

    printf("Player 2: ");
    player2_input = getchar();
    getchar();

    // Move the players
    switch (player1_input) {
      case UP:
        if (player1_y > 1) {
          player1_y--;
        }
        break;
      case DOWN:
        if (player1_y < (HEIGHT - 2)) {
          player1_y++;
        }
        break;
    }

    int ai_move = rand() % 3;
    if (ai_move == 0) {
      if (player2_y > 1) {
        player2_y--;
      }
    } else if (ai_move == 1) {
      if (player2_y < (HEIGHT - 2)) {
        player2_y++;
      }
    }

    // Move the ball
    ball_x += ball_dx;
    ball_y += ball_dy;

    // Check for collisions
    if (ball_x == 0) {
      score2++;
      ball_x = BALL_X;
      ball_y = BALL_Y;
      ball_dx = 1;
      ball_dy = 1;
    } else if (ball_x == (WIDTH - 1)) {
      score1++;
      ball_x = BALL_X;
      ball_y = BALL_Y;
      ball_dx = -1;
      ball_dy = 1;
    }

    if (ball_y == 0 || ball_y == (HEIGHT - 1)) {
      ball_dy *= -1;
    }

    if ((ball_x == player1_x) && (ball_y >= player1_y - 1 && ball_y <= player1_y + 1)) {
      ball_dx *= -1;
    }

    if ((ball_x == player2_x) && (ball_y >= player2_y - 1 && ball_y <= player2_y + 1)) {
      ball_dx *= -1;
    }

    // Check for game over
    if (score1 == 10 || score2 == 10) {
      if (score1 == 10) {
        printf("Player 1 wins!\n");
      } else {
        printf("Player 2 wins!\n");
      }
      break;
    }
  }

  return 0;
}