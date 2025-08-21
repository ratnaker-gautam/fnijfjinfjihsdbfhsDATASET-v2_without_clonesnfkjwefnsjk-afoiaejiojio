//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  // Seed the random number generator with the current time
  srand(time(NULL));
  
  // Roll a 6-sided die
  int die1 = rand() % 6 + 1;
  printf("You rolled a %d on the first die.\n", die1);
  
  // Roll a 20-sided die
  int die2 = rand() % 20 + 1;
  printf("You rolled a %d on the second die.\n", die2);
  
  // Roll a 100-sided die
  int die3 = rand() % 100 + 1;
  printf("You rolled a %d on the third die.\n", die3);
  
  // Roll a 4-sided die (like a pyramid-shaped die)
  int die4 = rand() % 4 + 1;
  printf("You rolled a %d on the fourth die.\n", die4);
  
  // Roll a 10-sided die (like a pentagonal prism-shaped die)
  int die5 = rand() % 10 + 1;
  printf("You rolled a %d on the fifth die.\n", die5);
  
  // Roll a 12-sided die (like a dodecahedron-shaped die)
  int die6 = rand() % 12 + 1;
  printf("You rolled a %d on the sixth die.\n", die6);
  
  // Roll a 8-sided die (like an octahedron-shaped die)
  int die7 = rand() % 8 + 1;
  printf("You rolled a %d on the seventh die.\n", die7);
  
  // Roll a 30-sided die (like an icosidodecahedron-shaped die)
  int die8 = rand() % 30 + 1;
  printf("You rolled a %d on the eighth die.\n", die8);
  
  // Roll a 60-sided die (like a rhombicosidodecahedron-shaped die)
  int die9 = rand() % 60 + 1;
  printf("You rolled a %d on the ninth die.\n", die9);
  
  // Roll a 1000-sided die
  int die10 = rand() % 1000 + 1;
  printf("You rolled a %d on the tenth die.\n", die10);
  
  return 0;
}