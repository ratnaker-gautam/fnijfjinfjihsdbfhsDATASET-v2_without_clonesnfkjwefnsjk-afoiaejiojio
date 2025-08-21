//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

int main() {
  // The infamous "Giraffe" program
  // Because who doesn't love giraffes, right?

  // Declare some variables, because why not?
  int num_giraffes = 5;
  char giraffe_names[MAX_STR_LEN][20];
  int giraffe_heights[MAX_STR_LEN];
  int giraffe_necks[MAX_STR_LEN];
  int giraffe_spots[MAX_STR_LEN];

  // Initialize our giraffes
  for (int i = 0; i < num_giraffes; i++) {
    // Generate a name for our giraffe
    srand(i);
    snprintf(giraffe_names[i], sizeof(giraffe_names[i]), "Giraffe %d", i);

    // Set their height, neck length, and spot count randomly
    giraffe_heights[i] = rand() % 10 + 1;
    giraffe_necks[i] = rand() % 10 + 1;
    giraffe_spots[i] = rand() % 10 + 1;
  }

  // Print out our giraffes
  for (int i = 0; i < num_giraffes; i++) {
    printf("Giraffe %d: %s\n", i, giraffe_names[i]);
    printf("  Height: %d\n", giraffe_heights[i]);
    printf("  Neck Length: %d\n", giraffe_necks[i]);
    printf("  Spot Count: %d\n", giraffe_spots[i]);
  }

  // And now, the moment you've all been waiting for...
  // THE GIRAFFE POETRY!
  for (int i = 0; i < num_giraffes; i++) {
    printf("Oh giraffe, with spots so fine\n");
    printf("Your neck is long, your height divine\n");
    printf("You munch on leaves with graceful ease\n");
    printf("And with each step, the ground does cease\n");
    printf("To be still, for all is in motion\n");
    printf("When you walk, the earth is a vision\n");
  }

  return 0;
}