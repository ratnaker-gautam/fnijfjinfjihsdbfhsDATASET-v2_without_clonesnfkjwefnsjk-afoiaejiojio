//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: asynchronous
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <stdio.h>
#include <stdbool.h>
#include <pthread.h>

#define WIDTH 80
#define HEIGHT 24

#define MAX_ROOMS 10
#define MIN_ROOM_SIZE 6
#define MAX_ROOM_SIZE 10

typedef struct {
  int x1, y1, x2, y2;
} Room;

typedef struct {
  int x, y;
} Point;

Room rooms[MAX_ROOMS];
int num_rooms;

char map[WIDTH][HEIGHT];

void generate_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      map[x][y] = '#';
    }
  }

  for (int i = 0; i < num_rooms; i++) {
    int w = rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE) + MIN_ROOM_SIZE;
    int h = rand() % (MAX_ROOM_SIZE - MIN_ROOM_SIZE) + MIN_ROOM_SIZE;
    int x = rand() % (WIDTH - w - 1) + 1;
    int y = rand() % (HEIGHT - h - 1) + 1;

    Room room = {x, y, x + w, y + h};
    rooms[i] = room;

    for (int j = room.y1; j < room.y2; j++) {
      for (int k = room.x1; k < room.x2; k++) {
        map[k][j] = '.';
      }
    }
  }
}

void print_map() {
  for (int y = 0; y < HEIGHT; y++) {
    for (int x = 0; x < WIDTH; x++) {
      printf("%c", map[x][y]);
    }
    printf("\n");
  }
}

bool is_valid_move(Point* point) {
  return point->x >= 0 && point->x < WIDTH && point->y >= 0 && point->y < HEIGHT && map[point->x][point->y] == '.';
}

void* player_thread(void* arg) {
  Point* point = (Point*)arg;

  while (true) {
    char input = getchar();

    switch (input) {
      case 'w':
        if (is_valid_move(&(Point){point->x, point->y - 1})) {
          point->y--;
        }
        break;
      case 'a':
        if (is_valid_move(&(Point){point->x - 1, point->y})) {
          point->x--;
        }
        break;
      case 's':
        if (is_valid_move(&(Point){point->x, point->y + 1})) {
          point->y++;
        }
        break;
      case 'd':
        if (is_valid_move(&(Point){point->x + 1, point->y})) {
          point->x++;
        }
        break;
      case 'q':
        exit(0);
        break;
    }

    map[point->x][point->y] = '@';
    print_map();
    map[point->x][point->y] = '.';
  }

  return NULL;
}

int main() {
  srand(time(NULL));

  num_rooms = rand() % MAX_ROOMS + 1;
  generate_map();

  Point player = {WIDTH / 2, HEIGHT / 2};

  pthread_t thread;
  pthread_create(&thread, NULL, player_thread, &player);

  while (true) {
    usleep(100000);
  }

  return 0;
}