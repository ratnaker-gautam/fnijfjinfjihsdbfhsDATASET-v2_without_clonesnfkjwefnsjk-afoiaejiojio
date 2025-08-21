//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define RED    "\033[0;31m"
#define GREEN  "\033[0;32m"
#define YELLOW "\033[0;33m"
#define RESET  "\033[0m"

int main() {
  int state = 0;
  int time = 0;

  while (1) {
    time++;

    // Update the traffic light state
    if (time % 10 == 0) {
      switch (state) {
        case 0:
          state = 1;
          break;
        case 1:
          state = 2;
          break;
        case 2:
          state = 3;
          break;
        case 3:
          state = 0;
          break;
      }
    }

    // Display the traffic light
    printf("\r");
    switch (state) {
      case 0:
        printf("%s         \n", RED "  RED  " RESET);
        printf("%s         \n", YELLOW "YELLOW" RESET);
        printf("%s         \n", GREEN " GREEN " RESET);
        break;
      case 1:
        printf("%s         \n", RED "  RED  " RESET);
        printf("%s         \n", GREEN "YELLOW" RESET);
        printf("%s         \n", GREEN " GREEN " RESET);
        break;
      case 2:
        printf("%s         \n", GREEN "  RED  " RESET);
        printf("%s         \n", GREEN "YELLOW" RESET);
        printf("%s         \n", RED " GREEN " RESET);
        break;
      case 3:
        printf("%s         \n", GREEN "  RED  " RESET);
        printf("%s         \n", GREEN "YELLOW" RESET);
        printf("%s         \n", RED " GREEN " RESET);
        break;
    }

    // Slow down the program
    usleep(50000);
  }

  return 0;
}