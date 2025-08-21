//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

#define MAX_DICE 10
#define MAX_SIDES 100

typedef struct die {
  int sides;
  int value;
} die;

typedef struct dice_set {
  die dice[MAX_DICE];
  int num_dice;
} dice_set;

void roll_die(die *d) {
  d->value = rand() % d->sides + 1;
}

void roll_dice(dice_set *ds) {
  for (int i = 0; i < ds->num_dice; i++) {
    roll_die(&ds->dice[i]);
  }
}

int get_total(dice_set *ds) {
  int total = 0;
  for (int i = 0; i < ds->num_dice; i++) {
    total += ds->dice[i].value;
  }
  return total;
}

void print_dice(dice_set *ds) {
  for (int i = 0; i < ds->num_dice; i++) {
    printf("%d ", ds->dice[i].value);
  }
  printf("\n");
}

int main() {
  srand(time(NULL));

  dice_set ds;
  ds.num_dice = 2;
  ds.dice[0].sides = 6;
  ds.dice[1].sides = 8;

  printf("Rolling the dice...\n");
  roll_dice(&ds);
  print_dice(&ds);

  int total = get_total(&ds);
  printf("Total: %d\n", total);

  return 0;
}