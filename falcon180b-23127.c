//Falcon-180B DATASET v1.0 Category: Haunted House Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

char map[10][10];
int player_x, player_y;

void generate_map() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      map[i][j] = rand() % 3;
    }
  }
}

void print_map() {
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      if (map[i][j] == 1) {
        printf("X ");
      } else if (map[i][j] == 2) {
        printf("O ");
      } else {
        printf("%c ", 'A' + (i * 10 + j));
      }
    }
    printf("\n");
  }
}

void move(int dx, int dy) {
  if (map[player_x + dx][player_y + dy] == 0) {
    player_x += dx;
    player_y += dy;
  }
}

int main() {
  srand(time(NULL));
  generate_map();
  player_x = player_y = 0;
  print_map();

  while (1) {
    char input[100];
    fgets(input, 100, stdin);
    input[strcspn(input, "\n")] = '\0';

    if (input[0] == 'q') {
      break;
    } else if (isalpha(input[0])) {
      move(input[0] - 'a', 0);
      move(0, input[1] - '0');
    } else if (input[0] =='s') {
      system("clear");
      print_map();
    }
  }

  return 0;
}