//GEMINI-pro DATASET v1.0 Category: Game ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 10

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  Point snake[MAX_SIZE];
  int length;
  int direction;
} Snake;

typedef struct {
  int x;
  int y;
} Food;

void initializeSnake(Snake *snake) {
  snake->length = 3;
  snake->direction = 0;
  for (int i = 0; i < snake->length; i++) {
    snake->snake[i].x = 0;
    snake->snake[i].y = i;
  }
}

void initializeFood(Food *food) {
  srand(time(NULL));
  food->x = rand() % MAX_SIZE;
  food->y = rand() % MAX_SIZE;
}

void drawSnake(Snake *snake) {
  for (int i = 0; i < snake->length; i++) {
    printf("%c", '#');
  }
  printf("\n");
}

void drawFood(Food *food) {
  printf("%c", '*');
}

void moveSnake(Snake *snake) {
  Point newHead;
  switch (snake->direction) {
    case 0:
      newHead.x = snake->snake[0].x;
      newHead.y = snake->snake[0].y - 1;
      break;
    case 1:
      newHead.x = snake->snake[0].x + 1;
      newHead.y = snake->snake[0].y;
      break;
    case 2:
      newHead.x = snake->snake[0].x;
      newHead.y = snake->snake[0].y + 1;
      break;
    case 3:
      newHead.x = snake->snake[0].x - 1;
      newHead.y = snake->snake[0].y;
      break;
  }
  for (int i = snake->length - 1; i > 0; i--) {
    snake->snake[i] = snake->snake[i - 1];
  }
  snake->snake[0] = newHead;
}

int main() {
  Snake snake;
  Food food;
  initializeSnake(&snake);
  initializeFood(&food);

  while (1) {
    system("clear");
    drawSnake(&snake);
    drawFood(&food);
    moveSnake(&snake);
    if (snake.snake[0].x == food.x && snake.snake[0].y == food.y) {
      snake.length++;
      initializeFood(&food);
    }
    usleep(100000);
  }

  return 0;
}