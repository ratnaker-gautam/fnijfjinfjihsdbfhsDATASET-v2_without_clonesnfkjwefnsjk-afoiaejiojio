//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void) {
  int die1, die2, total;

  srand(time(NULL));

  printf("Two households, both alike in dignity,\n");
  printf("In fair Verona, where we lay our scene,\n");
  printf("From ancient grudge break to new mutiny,\n");
  printf("Where civil blood makes civil hands unclean.\n\n");

  printf("From forth the fatal loins of these two foes\n");
  printf("A pair of star-cross'd lovers take their life;\n");
  printf("Whose misadventured piteous overthrows\n");
  printf("Do with their death bury their parents' strife.\n\n");

  printf("But wherefore do we come to mar this feast?\n");
  printf("And wherefore have we come to this sad cry?\n");
  printf("To tell of deaths and timeless infinite,\n");
  printf("And of a pair of lovers' tragic die.\n\n");

  printf("O, cast no blame upon thy gentle stars,\n");
  printf("But blame thy cruel fate and adverse doom,\n");
  printf("Which, when thy dice of love did throw thy wars,\n");
  printf("Did make thy numbers come too soon or too late.\n\n");

  printf("Now, let us roll the dice and see,\n");
  printf("What fate has chosen for our star-cross'd lovers' destiny.\n\n");

  die1 = rand() % 6 + 1;
  die2 = rand() % 6 + 1;
  total = die1 + die2;

  printf("Romeo's die has landed on a %d.\n", die1);
  printf("Juliet's die has landed on a %d.\n", die2);
  printf("The total is %d.\n\n", total);

  if (total == 2) {
    printf("Ala, a cruel fate has befallen our lovers twain.\n");
    printf("Their love was doomed from the very start.\n");
    printf("They shall never be together in this life or the next.\n");
  } else if (total == 3) {
    printf("A glimmer of hope remains for our star-cross'd lovers.\n");
    printf("Their love may yet overcome the obstacles that lie in their way.\n");
    printf("But their path will be fraught with peril and heartache.\n");
  } else if (total == 4) {
    printf("A twist of fate has brought our lovers together.\n");
    printf("They shall find solace in each other's arms.\n");
    printf("But their love will not be without its challenges.\n");
  } else if (total == 5) {
    printf("A strong and lasting love is in the stars for our star-cross'd lovers.\n");
    printf("They shall overcome all obstacles and live happily ever after.\n");
    printf("Their love will be a beacon of hope for all who believe in true love.\n");
  } else if (total == 6) {
    printf("A tragic end awaits our star-cross'd lovers.\n");
    printf("Their love will be cut short by a cruel twist of fate.\n");
    printf("Their deaths will be a tragedy for all who knew them.\n");
  }

  printf("\nSo ends the tale of our star-cross'd lovers.\n");
  printf("May their love story serve as a reminder that even in the darkest of times,\n");
  printf("hope can still prevail.\n");

  return 0;
}