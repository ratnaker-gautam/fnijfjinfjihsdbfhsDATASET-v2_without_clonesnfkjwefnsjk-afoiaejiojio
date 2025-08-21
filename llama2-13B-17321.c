//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BRAVE_MODE 1

int main() {
  // Brave knight's tale
  printf("In a land far, far away...\n");
  if (BRAVE_MODE) {
    printf("where the brave knight Sir C Courageous ruled the kingdom with his trusty steed Sir C Speed;\n");
  } else {
    printf("where the timid knight Sir T Terrified cowered in his tower, afraid to face the dragon;\n");
  }

  // Math magic
  int magicNumber = 42;
  if (BRAVE_MODE) {
    magicNumber = 13 * 3 + 7;
  } else {
    magicNumber = 13 * 3 - 7;
  }

  // Epic battle
  int dragonHealth = 100;
  if (BRAVE_MODE) {
    dragonHealth -= 5;
  } else {
    dragonHealth += 5;
  }

  printf("The dragon's health: %d\n", dragonHealth);

  // Treasure hoard
  int treasure = 0;
  if (BRAVE_MODE) {
    treasure = 5 * magicNumber;
  } else {
    treasure = -5 * magicNumber;
  }

  printf("The treasure: %d\n", treasure);

  // Royal feast
  int feast = 0;
  if (BRAVE_MODE) {
    feast = 10 * treasure;
  } else {
    feast = -10 * treasure;
  }

  printf("The royal feast: %d\n", feast);

  return 0;
}