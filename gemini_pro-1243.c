//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A blushing beauty's graph with 'n' nodes can be colored with 'm' colors
#define BLUSHING_BEAUTY_GRAPH_SIZE 10
#define COLORS_FOR_BEAUTY 4

// Each node's heart is pure, but its edges may entangle
int graph[BLUSHING_BEAUTY_GRAPH_SIZE][BLUSHING_BEAUTY_GRAPH_SIZE];

// Color each node's heart with a captivating hue
int colors[BLUSHING_BEAUTY_GRAPH_SIZE];

// A symphony of colors to adorn the beauty's graph
char *color_names[] = {"Blushing Pink", "Rosy Red", "Lavender Lace", "Ivory"};

// A function that sets every heart aflutter with its color
bool is_safe(int node, int color) {
  for (int i = 0; i < BLUSHING_BEAUTY_GRAPH_SIZE; i++) {
    if (graph[node][i] && colors[i] == color) {
      return false;
    }
  }
  return true;
}

// A graceful dance to color each node's heart
bool color_graph(int node) {
  if (node == BLUSHING_BEAUTY_GRAPH_SIZE) {
    return true;
  }

  for (int color = 1; color <= COLORS_FOR_BEAUTY; color++) {
    if (is_safe(node, color)) {
      colors[node] = color;
      if (color_graph(node + 1)) {
        return true;
      }
      colors[node] = 0;
    }
  }

  return false;
}

// Unveiling the grand masterpiece of colorful hearts
void print_colored_graph() {
  printf("\nOur Blushing Beauty's Graph Adorned with Passionate Hues:\n");
  for (int i = 0; i < BLUSHING_BEAUTY_GRAPH_SIZE; i++) {
    printf("Node %d: %s\n", i + 1, color_names[colors[i] - 1]);
  }

  printf("\nAs each heart finds its soulmate color,\nA tapestry of love and beauty unfolds...\n\n");
}

int main() {
  // A symphony of connections, where hearts intertwine
  graph[0][1] = 1;
  graph[0][2] = 1;
  graph[0][3] = 1;
  graph[1][2] = 1;
  graph[1][4] = 1;
  graph[2][3] = 1;
  graph[2][4] = 1;
  graph[3][4] = 1;
  graph[3][5] = 1;
  graph[4][5] = 1;
  graph[4][6] = 1;
  graph[5][6] = 1;
  graph[5][7] = 1;
  graph[6][7] = 1;
  graph[6][8] = 1;
  graph[7][8] = 1;
  graph[7][9] = 1;

  // Embark on a journey to color the graph with passion and grace
  if (color_graph(0)) {
    print_colored_graph();
  } else {
    printf("Alas, no harmonious coloring could be found for this graph.\n");
  }

  return 0;
}