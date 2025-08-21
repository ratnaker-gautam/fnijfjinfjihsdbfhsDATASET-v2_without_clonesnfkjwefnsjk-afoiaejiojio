//LLAMA2-13B DATASET v1.0 Category: Recursive ; Style: brave
#include <stdio.h>
#include <stdlib.h>

// Function to print a brave knight's battle cry
void knight_battle_cry(int level) {
  if (level == 1) {
    printf("Boo-yah! \n");
  } else if (level == 2) {
    printf("Huzzah! \n");
  } else if (level == 3) {
    printf("Yaaas, queenslayer! \n");
  } else {
    printf("Bow down, mortals! \n");
  }
}

// Function to print a brave knight's name
void knight_name(int level) {
  if (level == 1) {
    printf("Sir Cedric of Tidworth \n");
  } else if (level == 2) {
    printf("Sir Lancelot of the Lake \n");
  } else if (level == 3) {
    printf("Sir Galahad the Pure \n");
  } else {
    printf("Sir Percival the Brave \n");
  }
}

// Function to print a brave knight's armor
void knight_armor(int level) {
  if (level == 1) {
    printf("Leather armor and a trusty shield \n");
  } else if (level == 2) {
    printf("Plate armor and a mighty sword \n");
  } else if (level == 3) {
    printf("Enchanted armor and a holy grail \n");
  } else {
    printf("Chain mail and a battle-axe \n");
  }
}

int main() {
  int level = 3; // Brave knight level

  // Print the brave knight's name
  knight_name(level);

  // Print the brave knight's battle cry
  knight_battle_cry(level);

  // Print the brave knight's armor
  knight_armor(level);

  return 0;
}