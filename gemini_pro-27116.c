//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAZE_SIZE 10

int maze[MAZE_SIZE][MAZE_SIZE] = {
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 1, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 0, 1},
  {1, 0, 1, 0, 1, 0, 1, 0, 1, 1},
  {1, 0, 1, 0, 1, 0, 0, 0, 0, 1},
  {1, 0, 1, 1, 1, 1, 1, 1, 0, 1},
  {1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

typedef struct {
  int x;
  int y;
} Position;

typedef struct {
  Position start;
  Position end;
} Route;

pthread_mutex_t lock;

void *findRoute(void *arg) {
  Route *route = (Route *)arg;

  int x = route->start.x;
  int y = route->start.y;

  while (x != route->end.x || y != route->end.y) {
    pthread_mutex_lock(&lock);
    if (maze[x][y] == 1) {
      pthread_mutex_unlock(&lock);
      break;
    }
    maze[x][y] = 1;
    pthread_mutex_unlock(&lock);

    if (x + 1 < MAZE_SIZE && maze[x + 1][y] == 0) {
      x++;
    } else if (y + 1 < MAZE_SIZE && maze[x][y + 1] == 0) {
      y++;
    } else if (x - 1 >= 0 && maze[x - 1][y] == 0) {
      x--;
    } else if (y - 1 >= 0 && maze[x][y - 1] == 0) {
      y--;
    }
  }

  if (x == route->end.x && y == route->end.y) {
    printf("Found route: ");
    Position pos = route->start;
    printf("(%d, %d)", pos.x, pos.y);
    while (pos.x != route->end.x || pos.y != route->end.y) {
      if (pos.x + 1 < MAZE_SIZE && maze[pos.x + 1][pos.y] == 1) {
        pos.x++;
      } else if (pos.y + 1 < MAZE_SIZE && maze[pos.x][pos.y + 1] == 1) {
        pos.y++;
      } else if (pos.x - 1 >= 0 && maze[pos.x - 1][pos.y] == 1) {
        pos.x--;
      } else if (pos.y - 1 >= 0 && maze[pos.x][pos.y - 1] == 1) {
        pos.y--;
      }
      printf(" -> (%d, %d)", pos.x, pos.y);
    }
    printf("\n");
  }

  return NULL;
}

int main() {
  pthread_t threads[4];

  Route routes[4] = {
    {{1, 1}, {9, 8}},
    {{1, 8}, {9, 1}},
    {{9, 1}, {1, 8}},
    {{9, 8}, {1, 1}}
  };

  pthread_mutex_init(&lock, NULL);

  for (int i = 0; i < 4; i++) {
    pthread_create(&threads[i], NULL, findRoute, &routes[i]);
  }

  for (int i = 0; i < 4; i++) {
    pthread_join(threads[i], NULL);
  }

  pthread_mutex_destroy(&lock);

  return 0;
}