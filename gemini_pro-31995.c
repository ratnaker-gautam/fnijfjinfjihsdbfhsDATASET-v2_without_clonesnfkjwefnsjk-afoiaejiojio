//GEMINI-pro DATASET v1.0 Category: Traffic Light Controller ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define RED_LIGHT "\033[31m"
#define YELLOW_LIGHT "\033[33m"
#define GREEN_LIGHT "\033[32m"
#define RESET_COLOR "\033[0m"

void print_traffic_light(char* color) {
  printf("     _=====_                                 \n");
  printf("    |=  (9)  |                                 \n");
  printf("    |=  %s  |                                 \n", color);
  printf("    |=  (_)  |                                 \n");
  printf("    |========|                                 \n");
  printf("   .'########'.                                \n");
  printf("  /############\\                               \n");
  printf(" |#############|                               \n");
  printf(" |#############|                               \n");
  printf(" |#############|                               \n");
  printf(" |#############|                               \n");
  printf(" |#############|                               \n");
  printf(" '#############'                                \n");
  printf("---------------                                  \n\n");
}

int main() {
  srand(time(NULL));

  while (1) {
    // Generate a random number between 1 and 3 to determine the next traffic light color.
    int next_color = rand() % 3 + 1;

    // Print the current traffic light color.
    switch (next_color) {
      case 1:
        print_traffic_light(RED_LIGHT);
        sleep(5);
        break;
      case 2:
        print_traffic_light(YELLOW_LIGHT);
        sleep(1);
        break;
      case 3:
        print_traffic_light(GREEN_LIGHT);
        sleep(5);
        break;
    }
  }

  return 0;
}