//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 5
#define M 100000

int graph[N][N];
int colors[N];
int ncolors;

void init_graph() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      graph[i][j] = rand() % 2;
    }
  }
}

void print_graph() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      printf("%d ", graph[i][j]);
    }
    printf("\n");
  }
}

void init_colors() {
  for (int i = 0; i < N; i++) {
    colors[i] = -1;
  }
  ncolors = 0;
}

int is_safe(int v, int color) {
  for (int i = 0; i < N; i++) {
    if (graph[v][i] && colors[i] == color) {
      return 0;
    }
  }
  return 1;
}

int color_graph() {
  if (ncolors == N) {
    return 1;
  }

  for (int v = 0; v < N; v++) {
    if (colors[v] == -1) {
      for (int color = 0; color < N; color++) {
        if (is_safe(v, color)) {
          colors[v] = color;
          ncolors++;
          if (color_graph()) {
            return 1;
          }
          ncolors--;
          colors[v] = -1;
        }
      }
      return 0;
    }
  }

  return 0;
}

void print_colors() {
  for (int i = 0; i < N; i++) {
    printf("%d ", colors[i]);
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  init_graph();
  print_graph();

  init_colors();
  if (color_graph()) {
    printf("Graph colored with %d colors\n", ncolors);
    print_colors();
  } else {
    printf("Graph cannot be colored with %d colors\n", N);
  }

  return 0;
}