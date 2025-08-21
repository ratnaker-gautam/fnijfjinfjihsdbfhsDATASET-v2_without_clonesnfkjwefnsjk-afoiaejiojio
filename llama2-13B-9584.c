//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print a peace sign
void print_peace(int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("^-^");
    }
    printf("\n");
  }
}

// Function to print a smiley face
void print_smiley(int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf(":)");
    }
    printf("\n");
  }
}

// Function to print a heart
void print_heart(int size) {
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("❤️");
    }
    printf("\n");
  }
}

int main() {
  int size = 5; // Size of the peace sign, smiley face, and heart

  // Print a peace sign
  print_peace(size);
  printf("\n");

  // Print a smiley face
  print_smiley(size);
  printf("\n");

  // Print a heart
  print_heart(size);
  printf("\n");

  return 0;
}