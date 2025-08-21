//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: retro
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

const int WIDTH = 8;
const int HEIGHT = 4;
const int NUM_PAIRS = WIDTH * HEIGHT / 2;

typedef struct {
  int x;
  int y;
  bool visible;
} Card;

void print_grid(Card grid[WIDTH][HEIGHT]) {
  printf("\n  ");
  for (int i = 0; i < WIDTH; i++) {
    printf("%2d ", i);
  }
  printf("\n");

  for (int y = 0; y < HEIGHT; y++) {
    printf("%2d ", y);
    for (int x = 0; x < WIDTH; x++) {
      if (grid[x][y].visible) {
        printf("%2d ", grid[x][y].x * grid[x][y].y);
      } else {
        printf("## ");
      }
    }
    printf("\n");
  }
}

void init_grid(Card grid[WIDTH][HEIGHT]) {
  int values[NUM_PAIRS * 2];

  for (int i = 0; i < NUM_PAIRS; i++) {
    values[i * 2] = i + 1;
    values[i * 2 + 1] = i + 1;
  }

  for (int i = 0; i < NUM_PAIRS * 2; i++) {
    int index1 = rand() % (NUM_PAIRS * 2);
    int index2 = rand() % (NUM_PAIRS * 2);
    int temp = values[index1];
    values[index1] = values[index2];
    values[index2] = temp;
  }

  int index = 0;
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      grid[x][y].x = values[index] % 2;
      grid[x][y].y = values[index] / 2;
      grid[x][y].visible = false;
      index++;
    }
  }
}

bool check_match(Card card1, Card card2) {
  return card1.x == card2.x && card1.y == card2.y;
}

int main() {
  Card grid[WIDTH][HEIGHT];

  init_grid(grid);
  print_grid(grid);

  int turns = 0;
  int score = 0;
  int first_card_x = -1, first_card_y = -1;

  while (score < NUM_PAIRS) {
    printf("Enter the coordinates of the first card (x, y): ");
    scanf("%d, %d", &first_card_x, &first_card_y);
    while (first_card_x < 0 || first_card_x >= WIDTH || first_card_y < 0 || first_card_y >= HEIGHT) {
      printf("Invalid coordinates. Please enter again: ");
      scanf("%d, %d", &first_card_x, &first_card_y);
    }

    grid[first_card_x][first_card_y].visible = true;
    print_grid(grid);

    printf("Enter the coordinates of the second card (x, y): ");
    scanf("%d, %d", &first_card_x, &first_card_y);
    while (first_card_x < 0 || first_card_x >= WIDTH || first_card_y < 0 || first_card_y >= HEIGHT) {
      printf("Invalid coordinates. Please enter again: ");
      scanf("%d, %d", &first_card_x, &first_card_y);
    }

    grid[first_card_x][first_card_y].visible = true;
    print_grid(grid);

    turns++;

    if (check_match(grid[first_card_x][first_card_y], grid[first_card_x][first_card_y])) {
      score++;
      printf("Match! Score: %d\n", score);
    } else {
      printf("No match. Try again!\n");
      grid[first_card_x][first_card_y].visible = false;
      grid[first_card_x][first_card_y].visible = false;
    }
  }

  printf("Congratulations! You won in %d turns.\n", turns);

  return 0;
}