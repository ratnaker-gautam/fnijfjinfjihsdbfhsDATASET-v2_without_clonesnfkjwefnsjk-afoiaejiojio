//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: peaceful
#include <stdio.h>

// Define the colors and their corresponding ASCII characters
#define GREEN   "\033[32m"
#define BLUE    "\033[34m"
#define YELLOW  "\033[33m"
#define CLEAR   "\033[0m"

// Define the landscape
#define HILLS   "    _______"
#define TREES    "   /       \\"
#define RIVER    "  /         \\"
#define MOUNTAIN " /           \\"
#define SKY      " ___________"

// Define the printing functions
void print_hill(int row, int col) {
  printf("%s%c%s", HILLS, (row % 2) ? GREEN : CLEAR, (col % 2) ? BLUE : CLEAR);
}

void print_tree(int row, int col) {
  printf("%s%c%s", TREES, (row % 2) ? GREEN : CLEAR, (col % 2) ? YELLOW : CLEAR);
}

void print_river(int row, int col) {
  printf("%s%c%s", RIVER, (row % 2) ? GREEN : CLEAR, (col % 2) ? BLUE : CLEAR);
}

void print_mountain(int row, int col) {
  printf("%s%c%s", MOUNTAIN, (row % 2) ? GREEN : CLEAR, (col % 2) ? YELLOW : CLEAR);
}

void print_sky(int row, int col) {
  printf("%s%c%s", SKY, (row % 2) ? BLUE : CLEAR, (col % 2) ? GREEN : CLEAR);
}

int main() {
  int row, col;

  // Print the landscape
  for (row = 0; row < 10; row++) {
    for (col = 0; col < 10; col++) {
      switch (row * 2 + col % 2) {
        case 0: print_hill(row, col); break;
        case 1: print_tree(row, col); break;
        case 2: print_river(row, col); break;
        case 3: print_mountain(row, col); break;
        default: print_sky(row, col); break;
      }
    }
    printf("\n");
  }

  return 0;
}