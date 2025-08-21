//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>

void explore_space() {
  printf("You are exploring space on your spaceship.\n");
  printf("What direction do you want to go (N, S, E, W)? ");
  char direction = getchar();

  switch (direction) {
    case 'N':
      printf("You travel north.\n");
      break;
    case 'S':
      printf("You travel south.\n");
      break;
    case 'E':
      printf("You travel east.\n");
      break;
    case 'W':
      printf("You travel west.\n");
      break;
    default:
      printf("Invalid direction.\n");
  }

  printf("You have traveled a distance of 10 light-years.\n");
  printf("What would you like to do next? (F, B, T) ");
  char action = getchar();

  switch (action) {
    case 'F':
      printf("You fight a space battle.\n");
      break;
    case 'B':
      printf("You build a spaceship.\n");
      break;
    case 'T':
      printf("You travel to a new planet.\n");
      break;
    default:
      printf("Invalid action.\n");
  }

  printf("Thank you for playing.\n");
}

int main() {
  explore_space();

  return 0;
}