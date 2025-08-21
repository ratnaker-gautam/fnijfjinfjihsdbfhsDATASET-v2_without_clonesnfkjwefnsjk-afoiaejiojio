//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEPTH 5
#define MAX_NAME_LEN 20

void rec_draw_tree(int depth, char* name, int* height, int* width);
void draw_node(int depth, char* name, int height, int width);

int main() {
  int height = 0;
  int width = 0;
  char name[] = "Hello";
  rec_draw_tree(0, name, &height, &width);
  printf("Tree height: %d, width: %d\n", height, width);
  return 0;
}

void rec_draw_tree(int depth, char* name, int* height, int* width) {
  if (depth == 0) {
    draw_node(depth, name, *height, *width);
    return;
  }

  char* child_name[2];
  child_name[0] = name;
  child_name[1] = "World";

  int child_height[2];
  child_height[0] = *height;
  child_height[1] = *height;

  int child_width[2];
  child_width[0] = *width;
  child_width[1] = *width;

  rec_draw_tree(depth - 1, child_name[0], &child_height[0], &child_width[0]);
  rec_draw_tree(depth - 1, child_name[1], &child_height[1], &child_width[1]);

  draw_node(depth, name, *height, *width);
}

void draw_node(int depth, char* name, int height, int width) {
  if (depth == 0) {
    printf("  %s\n", name);
    return;
  }

  printf("  %s\n", name);
  for (int i = 0; i < depth; i++) {
    printf("    ");
  }

  draw_node(depth - 1, name, height, width);
}