//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAZE_SIZE 10

typedef struct {
  int x;
  int y;
} Point;

pthread_mutex_t mutex;

int maze[MAZE_SIZE][MAZE_SIZE];
int visited[MAZE_SIZE][MAZE_SIZE];
Point path[MAZE_SIZE * MAZE_SIZE];
int path_length;

void init_maze() {
  for (int i = 0; i < MAZE_SIZE; i++) {
    for (int j = 0; j < MAZE_SIZE; j++) {
      maze[i][j] = rand() % 2;
      visited[i][j] = 0;
    }
  }

  maze[0][0] = 0;
  maze[MAZE_SIZE - 1][MAZE_SIZE - 1] = 0;
}

int is_valid_path(Point point) {
  return point.x >= 0 && point.x < MAZE_SIZE && point.y >= 0 && point.y < MAZE_SIZE && !visited[point.x][point.y] && maze[point.x][point.y] == 0;
}

void find_path(Point point) {
  pthread_mutex_lock(&mutex);
  if (visited[point.x][point.y] || maze[point.x][point.y] == 1) {
    pthread_mutex_unlock(&mutex);
    return;
  }
  visited[point.x][point.y] = 1;
  path[path_length++] = point;
  pthread_mutex_unlock(&mutex);

  if (point.x == MAZE_SIZE - 1 && point.y == MAZE_SIZE - 1) {
    for (int i = 0; i < path_length; i++) {
      printf("(%d, %d)\n", path[i].x, path[i].y);
    }
    pthread_exit(NULL);
  }

  Point next_points[4] = {{point.x + 1, point.y}, {point.x - 1, point.y}, {point.x, point.y + 1}, {point.x, point.y - 1}};
  for (int i = 0; i < 4; i++) {
    if (is_valid_path(next_points[i])) {
      pthread_t thread;
      pthread_create(&thread, NULL, (void *(*)(void *))find_path, (void *)&next_points[i]);
      pthread_join(thread, NULL);
    }
  }
}

int main() {
  srand(time(NULL));
  init_maze();

  pthread_mutex_init(&mutex, NULL);

  Point start_point = {0, 0};
  pthread_t thread;
  pthread_create(&thread, NULL, (void *(*)(void *))find_path, (void *)&start_point);
  pthread_join(thread, NULL);

  pthread_mutex_destroy(&mutex);

  return 0;
}