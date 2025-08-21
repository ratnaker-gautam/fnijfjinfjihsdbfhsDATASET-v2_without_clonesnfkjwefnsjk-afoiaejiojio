//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MENU_OPTIONS 5
#define MAX_INPUT_LENGTH 20

int main() {
  // Initialize menu options
  char menu_options[MAX_MENU_OPTIONS][20];
  int current_option = 0;

  // Initialize input buffer
  char input[MAX_INPUT_LENGTH];

  // Print menu
  printf("Welcome to the C Programming Adventure!\n");
  printf("Choose your own adventure (type 'h' for help):\n");
  for (int i = 0; i < MAX_MENU_OPTIONS; i++) {
    printf("%d) %s\n", i + 1, menu_options[i]);
  }

  // Get input
  printf("Enter your choice (type 'q' to quit): ");
  fgets(input, MAX_INPUT_LENGTH, stdin);

  // Process input
  if (strcmp(input, "h") == 0) {
    printf("Help menu\n");
  } else if (strcmp(input, "q") == 0) {
    printf("Quitting...\n");
    exit(0);
  } else {
    current_option = atoi(input);
    if (current_option < 1 || current_option > MAX_MENU_OPTIONS) {
      printf("Invalid input. Please try again.\n");
    } else {
      // Do something awesome based on the chosen option! 😱
      switch (current_option) {
        case 1:
          printf("You chose option 1! 😄\n");
          break;
        case 2:
          printf("You chose option 2! 😱\n");
          break;
        case 3:
          printf("You chose option 3! 😍\n");
          break;
        case 4:
          printf("You chose option 4! 😠\n");
          break;
        case 5:
          printf("You chose option 5! 😅\n");
          break;
        default:
          printf("Invalid input. Please try again.\n");
          break;
      }
    }
  }

  return 0;
}