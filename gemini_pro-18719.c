//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAP_WIDTH 80
#define MAP_HEIGHT 25
#define NUM_ROOMS 10

typedef struct {
  int x1, y1, x2, y2;
} Room;

typedef struct {
  int x, y;
} Player;

typedef struct {
  int x, y;
  int hp;
  char symbol;
} Enemy;

Room rooms[NUM_ROOMS];
Player player;
Enemy enemies[10];
char map[MAP_HEIGHT][MAP_WIDTH];

void generate_map() {
  int i, j;

  // Initialize the map to be all walls
  for (i = 0; i < MAP_HEIGHT; i++) {
    for (j = 0; j < MAP_WIDTH; j++) {
      map[i][j] = '#';
    }
  }

  // Generate the rooms
  for (i = 0; i < NUM_ROOMS; i++) {
    int w = rand() % 5 + 5;
    int h = rand() % 5 + 5;
    int x = rand() % (MAP_WIDTH - w - 1) + 1;
    int y = rand() % (MAP_HEIGHT - h - 1) + 1;

    rooms[i] = (Room) { .x1 = x, .y1 = y, .x2 = x + w - 1, .y2 = y + h - 1 };

    // Carve out the room from the map
    for (j = y; j < y + h; j++) {
      for (int k = x; k < x + w; k++) {
        map[j][k] = '.';
      }
    }
  }

  // Connect the rooms with corridors
  for (i = 0; i < NUM_ROOMS - 1; i++) {
    int x1 = rooms[i].x1 + rand() % (rooms[i].x2 - rooms[i].x1 + 1);
    int y1 = rooms[i].y1 + rand() % (rooms[i].y2 - rooms[i].y1 + 1);
    int x2 = rooms[i + 1].x1 + rand() % (rooms[i + 1].x2 - rooms[i + 1].x1 + 1);
    int y2 = rooms[i + 1].y1 + rand() % (rooms[i + 1].y2 - rooms[i + 1].y1 + 1);

    // Carve out the corridor from the map
    for (j = y1; j != y2; j += (y2 - y1) / abs(y2 - y1)) {
      map[j][x1] = '.';
    }
    for (j = x1; j != x2; j += (x2 - x1) / abs(x2 - x1)) {
      map[y2][j] = '.';
    }
  }

  // Place the player in a random room
  player.x = rooms[rand() % NUM_ROOMS].x1 + rand() % (rooms[rand() % NUM_ROOMS].x2 - rooms[rand() % NUM_ROOMS].x1 + 1);
  player.y = rooms[rand() % NUM_ROOMS].y1 + rand() % (rooms[rand() % NUM_ROOMS].y2 - rooms[rand() % NUM_ROOMS].y1 + 1);

  // Place the enemies in random locations
  for (i = 0; i < 10; i++) {
    enemies[i].x = rand() % MAP_WIDTH;
    enemies[i].y = rand() % MAP_HEIGHT;
    enemies[i].hp = 10;
    enemies[i].symbol = 'E';
  }
}

void draw_map() {
  int i, j;

  // Clear the screen
  printf("\033[2J");

  // Draw the map
  for (i = 0; i < MAP_HEIGHT; i++) {
    for (j = 0; j < MAP_WIDTH; j++) {
      printf("%c", map[i][j]);
    }
    printf("\n");
  }

  // Draw the player
  printf("\033[%d;%dH@", player.y + 1, player.x + 1);

  // Draw the enemies
  for (i = 0; i < 10; i++) {
    printf("\033[%d;%dH%c", enemies[i].y + 1, enemies[i].x + 1, enemies[i].symbol);
  }
}

void update_player(int dx, int dy) {
  // Check if the player is trying to move into a wall
  if (map[player.y + dy][player.x + dx] == '#') {
    return;
  }

  // Move the player
  player.x += dx;
  player.y += dy;
}

void update_enemies() {
  int i;

  // Move the enemies toward the player
  for (i = 0; i < 10; i++) {
    int dx = player.x - enemies[i].x;
    int dy = player.y - enemies[i].y;

    if (abs(dx) > abs(dy)) {
      if (dx > 0) {
        enemies[i].x++;
      } else {
        enemies[i].x--;
      }
    } else {
      if (dy > 0) {
        enemies[i].y++;
      } else {
        enemies[i].y--;
      }
    }
  }
}

int main() {
  srand(time(NULL));

  generate_map();

  while (1) {
    draw_map();

    // Get the player's input
    int ch = getchar();

    // Handle the player's input
    switch (ch) {
      case 'w':
        update_player(0, -1);
        break;
      case 's':
        update_player(0, 1);
        break;
      case 'a':
        update_player(-1, 0);
        break;
      case 'd':
        update_player(1, 0);
        break;
      case 'q':
        return 0;
    }

    // Update the enemies
    update_enemies();
  }

  return 0;
}