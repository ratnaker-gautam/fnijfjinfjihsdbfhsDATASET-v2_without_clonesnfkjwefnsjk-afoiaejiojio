//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21

typedef enum {
  WALL,
  FLOOR,
  PLAYER,
  ENEMY,
  STAIRS_UP,
  STAIRS_DOWN
} Tile;

Tile dungeon[DUNGEON_WIDTH][DUNGEON_HEIGHT];

int player_x, player_y;
int enemy_count;
int dungeon_level;

void generate_dungeon() {
  // Initialize the dungeon to all walls
  for (int x = 0; x < DUNGEON_WIDTH; x++) {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
      dungeon[x][y] = WALL;
    }
  }

  // Create a room in the center of the dungeon
  int room_width = 20;
  int room_height = 10;
  int room_x = DUNGEON_WIDTH / 2 - room_width / 2;
  int room_y = DUNGEON_HEIGHT / 2 - room_height / 2;

  for (int x = room_x; x < room_x + room_width; x++) {
    for (int y = room_y; y < room_y + room_height; y++) {
      dungeon[x][y] = FLOOR;
    }
  }

  // Add some random rooms to the dungeon
  for (int i = 0; i < 10; i++) {
    int room_width = rand() % 10 + 5;
    int room_height = rand() % 10 + 5;
    int room_x = rand() % (DUNGEON_WIDTH - room_width);
    int room_y = rand() % (DUNGEON_HEIGHT - room_height);

    for (int x = room_x; x < room_x + room_width; x++) {
      for (int y = room_y; y < room_y + room_height; y++) {
        if (dungeon[x][y] == WALL) {
          dungeon[x][y] = FLOOR;
        }
      }
    }
  }

  // Add some walls to the dungeon to make it more interesting
  for (int i = 0; i < 100; i++) {
    int x = rand() % DUNGEON_WIDTH;
    int y = rand() % DUNGEON_HEIGHT;

    if (dungeon[x][y] == FLOOR) {
      dungeon[x][y] = WALL;
    }
  }

  // Add a player to the dungeon
  player_x = room_x + room_width / 2;
  player_y = room_y + room_height / 2;
  dungeon[player_x][player_y] = PLAYER;

  // Add some enemies to the dungeon
  enemy_count = 10;
  for (int i = 0; i < enemy_count; i++) {
    int x = rand() % DUNGEON_WIDTH;
    int y = rand() % DUNGEON_HEIGHT;

    if (dungeon[x][y] == FLOOR) {
      dungeon[x][y] = ENEMY;
    }
  }

  // Add stairs up and down to the dungeon
  dungeon[room_x + room_width / 2 - 1][room_y + room_height / 2] = STAIRS_UP;
  dungeon[room_x + room_width / 2 + 1][room_y + room_height / 2] = STAIRS_DOWN;
}

void draw_dungeon() {
  for (int y = 0; y < DUNGEON_HEIGHT; y++) {
    for (int x = 0; x < DUNGEON_WIDTH; x++) {
      switch (dungeon[x][y]) {
        case WALL:
          printf("#");
          break;
        case FLOOR:
          printf(".");
          break;
        case PLAYER:
          printf("@");
          break;
        case ENEMY:
          printf("E");
          break;
        case STAIRS_UP:
          printf("<");
          break;
        case STAIRS_DOWN:
          printf(">");
          break;
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Generate the dungeon
  generate_dungeon();

  // Draw the dungeon
  draw_dungeon();

  // Main game loop
  while (1) {
    // Get the player's input
    char input = getchar();

    // Move the player
    switch (input) {
      case 'w':
        if (dungeon[player_x][player_y - 1] == FLOOR) {
          dungeon[player_x][player_y] = FLOOR;
          player_y--;
          dungeon[player_x][player_y] = PLAYER;
        }
        break;
      case 's':
        if (dungeon[player_x][player_y + 1] == FLOOR) {
          dungeon[player_x][player_y] = FLOOR;
          player_y++;
          dungeon[player_x][player_y] = PLAYER;
        }
        break;
      case 'a':
        if (dungeon[player_x - 1][player_y] == FLOOR) {
          dungeon[player_x][player_y] = FLOOR;
          player_x--;
          dungeon[player_x][player_y] = PLAYER;
        }
        break;
      case 'd':
        if (dungeon[player_x + 1][player_y] == FLOOR) {
          dungeon[player_x][player_y] = FLOOR;
          player_x++;
          dungeon[player_x][player_y] = PLAYER;
        }
        break;
    }

    // Check for collisions with enemies
    for (int i = 0; i < enemy_count; i++) {
      if (dungeon[player_x + 1][player_y] == ENEMY) {
        printf("You died!\n");
        return 0;
      }
    }

    // Check for stairs
    if (dungeon[player_x][player_y] == STAIRS_UP) {
      dungeon_level++;
      generate_dungeon();
      draw_dungeon();
    } else if (dungeon[player_x][player_y] == STAIRS_DOWN) {
      dungeon_level--;
      generate_dungeon();
      draw_dungeon();
    }

    // Redraw the dungeon
    draw_dungeon();
  }

  return 0;
}