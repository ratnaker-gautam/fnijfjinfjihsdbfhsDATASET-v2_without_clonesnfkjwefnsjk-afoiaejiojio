//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main() {
  srand(time(NULL));
  int i, j, n, t, spooky_house;

  // Define the spooky house
  spooky_house = 12;

  // Create the haunted house
  for (i = 0; i < spooky_house; i++) {
    for (j = 0; j < spooky_house; j++) {
      printf(" ");
    }
    printf("O ");
    for (j = 0; j < spooky_house; j++) {
      printf(" ");
    }
    printf("\n");
  }

  // Place the ghostly figure
  printf("G ");

  // Move the ghostly figure
  n = rand() % 4;
  switch (n) {
    case 0:
      printf("W ");
      break;
    case 1:
      printf("E ");
      break;
    case 2:
      printf("S ");
      break;
    case 3:
      printf("N ");
      break;
  }

  // Create the sound of the ghostly figure moving
  t = rand() % 2;
  switch (t) {
    case 0:
      printf("Boo!\n");
      break;
    case 1:
      printf("Screech!\n");
      break;
  }

  // End the program
  printf("Thank you for visiting the haunted house.\n");
  return;
}