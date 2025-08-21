//GEMINI-pro DATASET v1.0 Category: Educational ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to print a happy face
void print_happy_face() {
  printf("       .-""""""-. \n"
         "      /  ( o  o )  \\ \n"
         "     /    \\  ^  /    \\  \n"
         "    /      ( Y )      \\ \n"
         "    |      /   \\      | \n"
         "    |    (  _  )    | \n"
         "     \\    \'._.'    /  \n"
         "      \\   . . .   /   \n"
         "        '---------'    \n\n");
}

int main() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Generate a random number between 1 and 100
  int number = random_range(1, 100);

  // Print a happy face if the number is even, otherwise print a sad face
  if (number % 2 == 0) {
    print_happy_face();
    printf("Yay! You're lucky today!\n");
  } else {
    printf("    .-.              .-.\n"
           "    \\o/             \\o/\n"
           "     |              |   \n"
           "     |              |    \n"
           "~ -- :              : -- ~\n"
           "     |              |   \n"
           "     |              |   \n"
           "    /o\\             /o\\\n"
           "   /   \\           /   \\\n"
           "  /     \\         /     \\\n"
           " /       \\       /       \\\n"
           "~ -- :           : -- ~\n"
           "  \\       /       \\       /\n"
           "   \\     /         \\     /\n"
           "    \\o/             \\o/\n"
           "     |              |   \n"
           "    /o\\             /o\\\n"
           "   /   \\           /   \\\n"
           "  /     \\         /     \\\n"
           " /       \\       /       \\\n"
           "~ -- :           : -- ~\n"
           "  \\       /       \\       /\n"
           "   \\     /         \\     /\n"
           "    \\o/             \\o/\n"
           "     |              |   \n"
           "     |              |    \n"
           "    /o\\             /o\\\n"
           "   /   \\           /   \\\n"
           "  /     \\         /     \\\n"
           " /       \\       /       \\\n"
           "~ -- :           : -- ~\n"
           "  \\       /       \\       /\n"
           "   \\     /         \\     /\n"
           "    \\o/             \\o/\n"
           "     |              |   \n"
           "~ -- :              : -- ~\n"
           "         ~ - - ~         \n");
    printf("Aww, you're not so lucky today.\n");
  }

  return 0;
}