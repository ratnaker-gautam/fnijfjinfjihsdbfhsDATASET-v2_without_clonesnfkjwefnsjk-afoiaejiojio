//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PRINT_WIDTH 80
#define PRINT_HEIGHT 25

int main() {
  char *name = "Alice";
  int age = 25;
  char *message = "Hello, world!";

  // Set up the printer
  printf("==============================\n");
  printf("  Printing in retro style...\n");
  printf("==============================\n");

  // Set up the paper
  printf("Paper size: %dx%d\n", PRINT_WIDTH, PRINT_HEIGHT);
  printf("Paper color: White\n");

  // Set up the font
  printf("Font: Courier New\n");
  printf("Font size: 12\n");

  // Set up the margins
  printf("Left margin: 1 inch\n");
  printf("Right margin: 1 inch\n");
  printf("Top margin: 1 inch\n");
  printf("Bottom margin: 1 inch\n");

  // Set up the background color
  printf("Background color: Black\n");

  // Set up the text color
  printf("Text color: White\n");

  // Set up the font style
  printf("Font style: Bold\n");

  // Print the name
  printf("Name: %s\n", name);

  // Print the age
  printf("Age: %d\n", age);

  // Print the message
  printf("Message: %s\n", message);

  // Print a line
  printf("==============================\n");

  // Print a rectangle
  printf("------------------------\n");
  for (int i = 0; i < PRINT_WIDTH; i++) {
    printf("-");
  }
  printf("\n");

  // Print a circle
  printf("-----------------\n");
  for (int i = 0; i < PRINT_HEIGHT; i++) {
    printf("o");
  }
  printf("\n");

  // Print a line
  printf("==============================\n");

  return 0;
}