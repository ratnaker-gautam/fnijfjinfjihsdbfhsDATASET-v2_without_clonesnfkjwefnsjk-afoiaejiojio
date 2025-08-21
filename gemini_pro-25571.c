//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 15
#define HEIGHT 10

typedef enum {
  LEFT,
  RIGHT,
  UP,
  DOWN
} Direction;

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position position;
  Direction direction;
} Ball;

typedef struct {
  Position position;
  int score;
} Player;

void draw_field(Player *player1, Player *player2, Ball *ball) {
  printf("\n");
  for (int i = 0; i < HEIGHT; i++) {
    for (int j = 0; j < WIDTH; j++) {
      if (i == player1->position.y && j == player1->position.x) {
        printf("|");
      } else if (i == player2->position.y && j == player2->position.x) {
        printf("|");
      } else if (i == ball->position.y && j == ball->position.x) {
        printf("O");
      } else {
        printf(" ");
      }
    }
    printf("\n");
  }
}

void move_ball(Ball *ball, Player *player1, Player *player2) {
  switch (ball->direction) {
    case LEFT:
      ball->position.x--;
      if (ball->position.x < 0) {
        player2->score++;
        ball->position.x = WIDTH / 2;
        ball->position.y = HEIGHT / 2;
        ball->direction = RIGHT;
      }
      if (ball->position.y == player1->position.y && ball->position.x == player1->position.x) {
        ball->direction = RIGHT;
      }
      break;
    case RIGHT:
      ball->position.x++;
      if (ball->position.x >= WIDTH) {
        player1->score++;
        ball->position.x = WIDTH / 2;
        ball->position.y = HEIGHT / 2;
        ball->direction = LEFT;
      }
      if (ball->position.y == player2->position.y && ball->position.x == player2->position.x) {
        ball->direction = LEFT;
      }
      break;
    case UP:
      ball->position.y--;
      if (ball->position.y < 0) {
        ball->direction = DOWN;
      }
      break;
    case DOWN:
      ball->position.y++;
      if (ball->position.y >= HEIGHT) {
        ball->direction = UP;
      }
      break;
  }
}

void move_player(Player *player, Direction direction) {
  switch (direction) {
    case UP:
      if (player->position.y > 0) {
        player->position.y--;
      }
      break;
    case DOWN:
      if (player->position.y < HEIGHT - 1) {
        player->position.y++;
      }
      break;
  }
}

int main() {
  Player player1 = {{0, HEIGHT / 2}, 0};
  Player player2 = {{WIDTH - 1, HEIGHT / 2}, 0};
  Ball ball = {{WIDTH / 2, HEIGHT / 2}, RIGHT};

  srand(time(NULL));

  while (1) {
    draw_field(&player1, &player2, &ball);
    printf("Player 1: %d\n", player1.score);
    printf("Player 2: %d\n", player2.score);

    if (player1.score >= 10 || player2.score >= 10) {
      break;
    }

    Direction direction;
    if (player2.position.y < ball.position.y) {
      direction = DOWN;
    } else if (player2.position.y > ball.position.y) {
      direction = UP;
    } else {
      direction = rand() % 2 == 0 ? UP : DOWN;
    }
    move_player(&player2, direction);

    move_ball(&ball, &player1, &player2);
  }

  if (player1.score >= 10) {
    printf("Player 1 wins!\n");
  } else {
    printf("Player 2 wins!\n");
  }

  return 0;
}