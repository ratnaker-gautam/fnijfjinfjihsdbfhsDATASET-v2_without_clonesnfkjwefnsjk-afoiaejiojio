//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between 1 and 6
int roll_dice() {
  return (rand() % 6) + 1;
}

// Function to print a dice
void print_dice(int num) {
  switch (num) {
    case 1:
      printf(" __\n"
             "/__\\\n"
             "|  |\n"
             "|  |\n"
             "|  |\n"
             "\\__/ \n");
      break;
    case 2:
      printf(" ____ \n"
             "| __ \\\n"
             "| |  |\n"
             "|    |\n"
             "| |  |\n"
             "\\____/ \n");
      break;
    case 3:
      printf("__ ____ \n"
             "\\__  __/ \n"
             "  |  |   \n"
             "  |  |   \n"
             "  |  |   \n"
             "/____/ \n");
      break;
    case 4:
      printf(" ____  ____\n"
             "| __ \\| __ \\\n"
             "| |  || |  |\n"
             "| |  || |  |\n"
             "| |  || |  |\n"
             "\\__/  \\__/  \n");
      break;
    case 5:
      printf("____ ____ \n"
             "| __ | __ |\n"
             "| |  || |  |\n"
             "| |__|| |__|\n"
             "|____||____|\n"
             "     ___    \n"
             "   .~(`-')~.  \n"
             "  /`.-' ,-'`.\\ \n"
             " /`.-'`_'_'`.-`.\\\n"
             "/`.-'`-'-'`.-`.\\\n"
             "~`\\_.-'-._/'~ \n");
      break;
    case 6:
      printf(" ____  ____  ____ \n"
             "| __ \\| __ \\| __ \\\n"
             "| |  || |  || |  |\n"
             "| |  || |  || |  |\n"
             "| |  || |  || |  |\n"
             "\\__/  \\__/  \\__/  \n");
      break;
  }
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Roll the dice
  int num = roll_dice();

  // Print the dice
  print_dice(num);

  return 0;
}