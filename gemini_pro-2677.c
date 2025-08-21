//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25

char map[MAP_HEIGHT][MAP_WIDTH];
int player_x, player_y;

void generate_map() {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (i == 0 || i == MAP_HEIGHT - 1 || j == 0 || j == MAP_WIDTH - 1) {
        map[i][j] = '#';
      } else {
        map[i][j] = '.';
      }
    }
  }
  
  // Randomly place some walls.
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      if (rand() % 100 < 20) {
        map[i][j] = '#';
      }
    }
  }
  
  // Place the player in a random location.
  player_x = rand() % (MAP_WIDTH - 2) + 1;
  player_y = rand() % (MAP_HEIGHT - 2) + 1;
}

void print_map() {
  for (int i = 0; i < MAP_HEIGHT; i++) {
    for (int j = 0; j < MAP_WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }
}

void move_player(int dx, int dy) {
  if (map[player_y + dy][player_x + dx] == '.') {
    map[player_y][player_x] = '.';
    player_x += dx;
    player_y += dy;
    map[player_y][player_x] = '@';
  }
}

int main() {
  srand(time(NULL));
  
  generate_map();
  print_map();
  
  while (1) {
    // Get the player's input.
    char input = getchar();
    
    // Move the player based on the input.
    switch (input) {
      case 'w':
        move_player(0, -1);
        break;
      case 's':
        move_player(0, 1);
        break;
      case 'a':
        move_player(-1, 0);
        break;
      case 'd':
        move_player(1, 0);
        break;
    }
    
    // Print the updated map.
    print_map();
  }
  
  return 0;
}