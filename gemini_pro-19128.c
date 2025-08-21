//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 21

// Tile types
#define TILE_WALL '#'
#define TILE_FLOOR '.'
#define TILE_PLAYER '@'
#define TILE_ENEMY 'E'

// Directions
#define DIR_UP 'w'
#define DIR_DOWN 's'
#define DIR_LEFT 'a'
#define DIR_RIGHT 'd'

// Player struct
typedef struct {
  int x;
  int y;
  int health;
} Player;

// Enemy struct
typedef struct {
  int x;
  int y;
  int health;
} Enemy;

// Dungeon struct
typedef struct {
  char tiles[DUNGEON_HEIGHT][DUNGEON_WIDTH];
  Player player;
  Enemy enemies[10];
} Dungeon;

// Function to generate a new dungeon
Dungeon generate_dungeon() {
  Dungeon dungeon;

  // Initialize tiles to walls
  for (int y = 0; y < DUNGEON_HEIGHT; y++) {
    for (int x = 0; x < DUNGEON_WIDTH; x++) {
      dungeon.tiles[y][x] = TILE_WALL;
    }
  }

  // Create rooms
  for (int i = 0; i < 10; i++) {
    int room_width = rand() % 6 + 3;
    int room_height = rand() % 6 + 3;
    int room_x = rand() % (DUNGEON_WIDTH - room_width - 2) + 1;
    int room_y = rand() % (DUNGEON_HEIGHT - room_height - 2) + 1;

    for (int y = room_y; y < room_y + room_height; y++) {
      for (int x = room_x; x < room_x + room_width; x++) {
        dungeon.tiles[y][x] = TILE_FLOOR;
      }
    }
  }

  // Create corridors
  for (int i = 0; i < 10; i++) {
    int corridor_length = rand() % 10 + 5;
    int corridor_x = rand() % (DUNGEON_WIDTH - corridor_length - 2) + 1;
    int corridor_y = rand() % (DUNGEON_HEIGHT - 2) + 1;
    int corridor_direction = rand() % 2;

    if (corridor_direction == 0) {
      for (int x = corridor_x; x < corridor_x + corridor_length; x++) {
        dungeon.tiles[corridor_y][x] = TILE_FLOOR;
      }
    } else {
      for (int y = corridor_y; y < corridor_y + corridor_length; y++) {
        dungeon.tiles[y][corridor_x] = TILE_FLOOR;
      }
    }
  }

  // Place player
  dungeon.player.x = DUNGEON_WIDTH / 2;
  dungeon.player.y = DUNGEON_HEIGHT / 2;
  dungeon.tiles[dungeon.player.y][dungeon.player.x] = TILE_PLAYER;

  // Place enemies
  for (int i = 0; i < 10; i++) {
    dungeon.enemies[i].x = rand() % DUNGEON_WIDTH;
    dungeon.enemies[i].y = rand() % DUNGEON_HEIGHT;
    dungeon.tiles[dungeon.enemies[i].y][dungeon.enemies[i].x] = TILE_ENEMY;
  }

  return dungeon;
}

// Function to print the dungeon
void print_dungeon(Dungeon dungeon) {
  for (int y = 0; y < DUNGEON_HEIGHT; y++) {
    for (int x = 0; x < DUNGEON_WIDTH; x++) {
      printf("%c", dungeon.tiles[y][x]);
    }
    printf("\n");
  }
}

// Function to handle player input
void handle_input(Dungeon *dungeon, char input) {
  switch (input) {
    case DIR_UP:
      if (dungeon->tiles[dungeon->player.y - 1][dungeon->player.x] != TILE_WALL) {
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_FLOOR;
        dungeon->player.y--;
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_PLAYER;
      }
      break;
    case DIR_DOWN:
      if (dungeon->tiles[dungeon->player.y + 1][dungeon->player.x] != TILE_WALL) {
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_FLOOR;
        dungeon->player.y++;
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_PLAYER;
      }
      break;
    case DIR_LEFT:
      if (dungeon->tiles[dungeon->player.y][dungeon->player.x - 1] != TILE_WALL) {
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_FLOOR;
        dungeon->player.x--;
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_PLAYER;
      }
      break;
    case DIR_RIGHT:
      if (dungeon->tiles[dungeon->player.y][dungeon->player.x + 1] != TILE_WALL) {
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_FLOOR;
        dungeon->player.x++;
        dungeon->tiles[dungeon->player.y][dungeon->player.x] = TILE_PLAYER;
      }
      break;
  }
}

// Function to update the game
void update_game(Dungeon *dungeon) {
  // Update enemies
  for (int i = 0; i < 10; i++) {
    // Move enemy towards player
    int dx = dungeon->player.x - dungeon->enemies[i].x;
    int dy = dungeon->player.y - dungeon->enemies[i].y;
    if (abs(dx) > abs(dy)) {
      if (dx > 0) {
        if (dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x + 1] != TILE_WALL) {
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_FLOOR;
          dungeon->enemies[i].x++;
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_ENEMY;
        }
      } else {
        if (dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x - 1] != TILE_WALL) {
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_FLOOR;
          dungeon->enemies[i].x--;
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_ENEMY;
        }
      }
    } else {
      if (dy > 0) {
        if (dungeon->tiles[dungeon->enemies[i].y + 1][dungeon->enemies[i].x] != TILE_WALL) {
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_FLOOR;
          dungeon->enemies[i].y++;
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_ENEMY;
        }
      } else {
        if (dungeon->tiles[dungeon->enemies[i].y - 1][dungeon->enemies[i].x] != TILE_WALL) {
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_FLOOR;
          dungeon->enemies[i].y--;
          dungeon->tiles[dungeon->enemies[i].y][dungeon->enemies[i].x] = TILE_ENEMY;
        }
      }
    }
  }
}

// Main game loop
int main() {
  srand(time(NULL));

  Dungeon dungeon = generate_dungeon();

  while (1) {
    print_dungeon(dungeon);

    char input = getchar();

    handle_input(&dungeon, input);
    update_game(&dungeon);
  }

  return 0;
}