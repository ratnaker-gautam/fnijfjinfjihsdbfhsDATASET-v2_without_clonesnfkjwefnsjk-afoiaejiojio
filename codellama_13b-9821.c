//Code Llama-13B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define game constants
#define WIDTH 80
#define HEIGHT 24
#define MAP_SIZE WIDTH * HEIGHT
#define NUM_ROOMS 10
#define ROOM_SIZE 10
#define PLAYER_X 40
#define PLAYER_Y 12

// Define game structures
typedef struct {
  int x;
  int y;
  char symbol;
} Room;

typedef struct {
  int x;
  int y;
  char symbol;
} Player;

// Define game functions
void generate_rooms(Room rooms[], int num_rooms) {
  for (int i = 0; i < num_rooms; i++) {
    rooms[i].x = rand() % (WIDTH - ROOM_SIZE);
    rooms[i].y = rand() % (HEIGHT - ROOM_SIZE);
    rooms[i].symbol = '*';
  }
}

void generate_player(Player *player) {
  player->x = PLAYER_X;
  player->y = PLAYER_Y;
  player->symbol = '@';
}

void print_map(Room rooms[], Player *player) {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player->x && y == player->y) {
        printf("%c", player->symbol);
      } else {
        printf("%c", rooms[x + y * WIDTH].symbol);
      }
    }
    printf("\n");
  }
}

void update_player(Player *player, int dir) {
  switch (dir) {
    case 'w':
      player->y--;
      break;
    case 'a':
      player->x--;
      break;
    case 's':
      player->y++;
      break;
    case 'd':
      player->x++;
      break;
  }
}

int main() {
  srand(time(NULL));

  Room rooms[MAP_SIZE];
  generate_rooms(rooms, NUM_ROOMS);

  Player player;
  generate_player(&player);

  while (1) {
    print_map(rooms, &player);

    char dir;
    scanf("%c", &dir);

    update_player(&player, dir);

    if (player.x < 0 || player.x >= WIDTH || player.y < 0 || player.y >= HEIGHT) {
      printf("Game Over\n");
      break;
    }
  }

  return 0;
}