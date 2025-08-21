//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 60
#define HEIGHT 20
#define BALL_SYMBOL 'O'
#define PADDLE_SYMBOL '|'
#define WALL_SYMBOL '#'

typedef struct {
  int x;
  int y;
} point_t;

typedef struct {
  point_t pos;
  point_t vel;
} ball_t;

typedef struct {
  point_t pos;
  int score;
} player_t;

void draw_screen(const ball_t *ball, const player_t *player1, const player_t *player2) {
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == 0 || i == HEIGHT - 1) {
        printf(WALL_SYMBOL);
      } else if (j == 0 || j == WIDTH - 1) {
        if (i == player1->pos.y) {
          printf(PADDLE_SYMBOL);
        } else if (i == player2->pos.y) {
          printf(PADDLE_SYMBOL);
        } else {
          printf(" ");
        }
      } else if (i == ball->pos.y && j == ball->pos.x) {
        printf(BALL_SYMBOL);
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_ball(ball_t *ball, const player_t *player1, const player_t *player2) {
  ball->pos.x += ball->vel.x;
  ball->pos.y += ball->vel.y;

  // Check if the ball hit the left or right wall
  if (ball->pos.x == 0 || ball->pos.x == WIDTH - 1) {
    ball->vel.x *= -1;
  }

  // Check if the ball hit the top or bottom wall
  if (ball->pos.y == 0 || ball->pos.y == HEIGHT - 1) {
    ball->vel.y *= -1;
  }

  // Check if the ball hit the left paddle
  if (ball->pos.x == player1->pos.x && ball->pos.y >= player1->pos.y - 2 && ball->pos.y <= player1->pos.y + 2) {
    ball->vel.x *= -1;
  }

  // Check if the ball hit the right paddle
  if (ball->pos.x == player2->pos.x && ball->pos.y >= player2->pos.y - 2 && ball->pos.y <= player2->pos.y + 2) {
    ball->vel.x *= -1;
  }
}

void move_player(player_t *player, int key) {
  if (key == 'w' && player->pos.y > 1) {
    player->pos.y--;
  } else if (key == 's' && player->pos.y < HEIGHT - 2) {
    player->pos.y++;
  }
}

int main() {
  srand(time(NULL));

  // Initialize the ball
  ball_t ball;
  ball.pos.x = WIDTH / 2;
  ball.pos.y = HEIGHT / 2;
  ball.vel.x = rand() % 2 == 0 ? -1 : 1;
  ball.vel.y = rand() % 2 == 0 ? -1 : 1;

  // Initialize the players
  player_t player1;
  player1.pos.x = 0;
  player1.pos.y = HEIGHT / 2;
  player1.score = 0;

  player_t player2;
  player2.pos.x = WIDTH - 1;
  player2.pos.y = HEIGHT / 2;
  player2.score = 0;

  // Main game loop
  while (1) {
    // Draw the screen
    draw_screen(&ball, &player1, &player2);

    // Get the player input
    char key1 = getchar();
    char key2 = getchar();

    // Move the ball
    move_ball(&ball, &player1, &player2);

    // Move the players
    move_player(&player1, key1);
    move_player(&player2, key2);

    // Check if a player has won
    if (ball.pos.x == 0) {
      player2.score++;
      printf("Player 2 wins!\n");
      break;
    } else if (ball.pos.x == WIDTH - 1) {
      player1.score++;
      printf("Player 1 wins!\n");
      break;
    }
  }

  return 0;
}