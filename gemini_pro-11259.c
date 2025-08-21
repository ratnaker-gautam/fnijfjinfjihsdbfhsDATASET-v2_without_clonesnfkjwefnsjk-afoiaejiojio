//GEMINI-pro DATASET v1.0 Category: Dice Roller ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
  int sides;
  int rolls;
} die_t;

typedef struct {
  die_t dice[10];
  int num_dice;
} dice_set_t;

void roll_die(die_t *die) {
  die->rolls++;
  die->sides = rand() % die->sides + 1;
}

void roll_dice_set(dice_set_t *dice_set) {
  for (int i = 0; i < dice_set->num_dice; i++) {
    roll_die(&dice_set->dice[i]);
  }
}

void print_die(die_t *die) {
  printf("Die with %d sides has been rolled %d times and landed on %d\n",
         die->sides, die->rolls, die->sides);
}

void print_dice_set(dice_set_t *dice_set) {
  for (int i = 0; i < dice_set->num_dice; i++) {
    print_die(&dice_set->dice[i]);
  }
}

int main(int argc, char **argv) {
  srand(time(NULL));

  dice_set_t dice_set;
  dice_set.num_dice = 5;

  for (int i = 0; i < dice_set.num_dice; i++) {
    dice_set.dice[i].sides = 6;
    dice_set.dice[i].rolls = 0;
  }

  roll_dice_set(&dice_set);
  print_dice_set(&dice_set);

  return 0;
}