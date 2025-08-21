//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PI 3.14159
#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

int main() {
  int happy_level = 0;
  float x, y, z;
  char name[50];

  // Initialize happy level to 0
  printf("Welcome to the Happy Arithmetic Program! \n");

  // Ask user for name
  printf("What's your name? ");
  scanf("%49s", name);
  printf("Hi there, %s! \n", name);

  // Start arithmetic games
  while (happy_level < 10) {
    // Game 1: Guess My Number
    printf("Game 1: Guess My Number\n");
    x = (float)rand() / RAND_MAX;
    y = (float)rand() / RAND_MAX;
    z = x + y;
    printf("My number is: %f + %f = %f\n", x, y, z);
    happy_level++;

    // Game 2: Addition Warp Speed
    printf("Game 2: Addition Warp Speed\n");
    x = (float)rand() / RAND_MAX;
    y = (float)rand() / RAND_MAX;
    z = x + y;
    printf("Your goal is to add %f and %f as fast as you can!\n", x, y);
    for (int i = 0; i < 10; i++) {
      printf("Current score: %f\n", z);
      x = (float)rand() / RAND_MAX;
      y = (float)rand() / RAND_MAX;
      z += x + y;
    }
    happy_level++;

    // Game 3: Subtraction Surprise
    printf("Game 3: Subtraction Surprise\n");
    x = (float)rand() / RAND_MAX;
    y = (float)rand() / RAND_MAX;
    z = x - y;
    printf("I'm thinking of a number between 0 and 100...\n");
    for (int i = 0; i < 10; i++) {
      int guess = (int)rand() % 101;
      if (guess < z) {
        printf("You're getting warmer...\n");
      } else {
        printf("Too cold...\n");
      }
    }
    happy_level++;

    // Game 4: Multiplication Mayhem
    printf("Game 4: Multiplication Mayhem\n");
    x = (float)rand() / RAND_MAX;
    y = (float)rand() / RAND_MAX;
    z = x * y;
    printf("My number is: %f x %f = %f\n", x, y, z);
    happy_level++;

    // Game 5: Division Dash
    printf("Game 5: Division Dash\n");
    x = (float)rand() / RAND_MAX;
    y = (float)rand() / RAND_MAX;
    z = x / y;
    printf("Your goal is to divide %f by %f as fast as you can!\n", x, y);
    for (int i = 0; i < 10; i++) {
      printf("Current score: %f\n", z);
      x = (float)rand() / RAND_MAX;
      y = (float)rand() / RAND_MAX;
      z = x / y;
    }
    happy_level++;
  }

  // Congratulate user on reaching highest happy level
  printf("Congratulations, you reached level %d! \n", happy_level);
  printf("You must be a math whiz! \n");

  return 0;
}