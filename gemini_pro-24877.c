//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

#define PLAYER_CHAR '@'
#define WALL_CHAR '#'
#define FLOOR_CHAR '.'
#define DOOR_CHAR '+'

#define NUM_ROOMS 10
#define MIN_ROOM_SIZE 5
#define MAX_ROOM_SIZE 10

typedef struct {
  int x, y;
} point;

typedef struct {
  point top_left, bottom_right;
} room;

room rooms[NUM_ROOMS];

int map[WIDTH][HEIGHT];

point player;

void init_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[x][y] = FLOOR_CHAR;
    }
  }
}

void place_rooms() {
  for (int i = 0; i < NUM_ROOMS; i++) {
    int w = rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE + 1) + MIN_ROOM_SIZE;
    int h = rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE + 1) + MIN_ROOM_SIZE;
    int x = rand() % (WIDTH - w);
    int y = rand() % (HEIGHT - h);

    rooms[i] = (room) {{x, y}, {x + w - 1, y + h - 1}};
  }
}

void connect_rooms() {
  for (int i = 0; i < NUM_ROOMS; i++) {
    for (int j = i + 1; j < NUM_ROOMS; j++) {
      if (rooms[i].bottom_right.x < rooms[j].top_left.x ||
          rooms[i].top_left.x > rooms[j].bottom_right.x ||
          rooms[i].bottom_right.y < rooms[j].top_left.y ||
          rooms[i].top_left.y > rooms[j].bottom_right.y)
        continue;

      int dx = (rooms[i].top_left.x + rooms[i].bottom_right.x) / 2;
      int dy = (rooms[i].top_left.y + rooms[i].bottom_right.y) / 2;

      map[dx][dy] = DOOR_CHAR;
    }
  }
}

void place_player() {
  player = (point) {rand() % WIDTH, rand() % HEIGHT};
}

void print_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      if (x == player.x && y == player.y) {
        printf("%c", PLAYER_CHAR);
      } else {
        printf("%c", map[x][y]);
      }
    }
    printf("\n");
  }
}

char get_input() {
  return getchar();
}

void move_player(char input) {
  switch (input) {
    case 'w':
      if (player.y > 0 && map[player.x][player.y - 1] != WALL_CHAR)
        player.y--;
      break;
    case 'a':
      if (player.x > 0 && map[player.x - 1][player.y] != WALL_CHAR)
        player.x--;
      break;
    case 's':
      if (player.y < HEIGHT - 1 && map[player.x][player.y + 1] != WALL_CHAR)
        player.y++;
      break;
    case 'd':
      if (player.x < WIDTH - 1 && map[player.x + 1][player.y] != WALL_CHAR)
        player.x++;
      break;
  }
}

int main() {
  srand(time(NULL));

  init_map();
  place_rooms();
  connect_rooms();
  place_player();

  while (1) {
    print_map();

    char input = get_input();
    move_player(input);
  }

  return 0;
}