//GEMINI-pro DATASET v1.0 Category: Pathfinding algorithms ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WIDTH 10
#define HEIGHT 10

typedef struct {
  int x;
  int y;
} Point;

typedef struct Node {
  struct Node *parent;
  Point point;
  int g;  // Cost from start to current node
  int h;  // Heuristic cost from current node to goal
  int f;  // Total cost (g + h)
} Node;

Node *start_node;
Node *goal_node;
Node *grid[WIDTH][HEIGHT];

bool is_valid_point(Point point) {
  return point.x >= 0 && point.x < WIDTH && point.y >= 0 && point.y < HEIGHT;
}

bool is_obstacle(Point point) {
  // For this example, we'll assume that the top-left corner is an obstacle
  return point.x == 0 && point.y == 0;
}

int heuristic(Node *node) {
  // Manhattan distance heuristic
  return abs(node->point.x - goal_node->point.x) + abs(node->point.y - goal_node->point.y);
}

Node *create_node(Point point, Node *parent) {
  Node *node = malloc(sizeof(Node));
  node->parent = parent;
  node->point = point;
  node->g = parent ? parent->g + 1 : 0;
  node->h = heuristic(node);
  node->f = node->g + node->h;
  return node;
}

void add_to_open_list(Node *node) {
  // Insert into open list based on f-score
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (grid[i / WIDTH][i % WIDTH] == NULL || grid[i / WIDTH][i % WIDTH]->f > node->f) {
      for (int j = WIDTH * HEIGHT - 1; j > i; j--) {
        grid[j / WIDTH][j % WIDTH] = grid[(j - 1) / WIDTH][(j - 1) % WIDTH];
      }
      grid[i / WIDTH][i % WIDTH] = node;
      return;
    }
  }
}

Node *get_lowest_f_score_node() {
  Node *lowest_f_score_node = NULL;
  for (int i = 0; i < WIDTH * HEIGHT; i++) {
    if (grid[i / WIDTH][i % WIDTH] != NULL &&
        (lowest_f_score_node == NULL || grid[i / WIDTH][i % WIDTH]->f < lowest_f_score_node->f)) {
      lowest_f_score_node = grid[i / WIDTH][i % WIDTH];
    }
  }
  return lowest_f_score_node;
}

bool is_goal(Node *node) {
  return node->point.x == goal_node->point.x && node->point.y == goal_node->point.y;
}

void print_path(Node *node) {
  if (node->parent != NULL) {
    print_path(node->parent);
  }
  printf("(%d, %d)\n", node->point.x, node->point.y);
}

void a_star() {
  Node *current_node = start_node;
  while (!is_goal(current_node)) {
    // Expand current node and add neighbors to open list
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        if (i == 0 && j == 0) {
          continue;
        }
        Point neighbor_point = {current_node->point.x + i, current_node->point.y + j};
        if (is_valid_point(neighbor_point) && !is_obstacle(neighbor_point)) {
          Node *neighbor_node = create_node(neighbor_point, current_node);
          add_to_open_list(neighbor_node);
        }
      }
    }

    // Get node with lowest f-score from open list
    current_node = get_lowest_f_score_node();
  }

  // Print path from start to goal
  print_path(current_node);
}

int main() {
  // Initialize grid
  for (int i = 0; i < WIDTH; i++) {
    for (int j = 0; j < HEIGHT; j++) {
      grid[i][j] = NULL;
    }
  }

  // Set start and goal nodes
  start_node = create_node((Point){0, 9}, NULL);
  goal_node = create_node((Point){9, 0}, NULL);

  // Run A* algorithm
  a_star();

  return 0;
}