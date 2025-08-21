//GEMINI-pro DATASET v1.0 Category: Memory Game ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PAIRS 10

typedef struct {
  int id;
  int value;
  int is_flipped;
} card_t;

card_t deck[MAX_PAIRS * 2];
int matched_pairs;
int turns;

void shuffle_deck() {
  int i, j, k;
  for (i = 0; i < MAX_PAIRS * 2; i++) {
    deck[i].id = i / 2;
    deck[i].value = rand() % 10 + 1;
    deck[i].is_flipped = 0;
  }

  // Shuffle the deck using the Fisher-Yates algorithm
  for (i = MAX_PAIRS * 2 - 1; i > 0; i--) {
    j = rand() % (i + 1);
    k = deck[i].id;
    deck[i].id = deck[j].id;
    deck[j].id = k;
  }
}

void print_board() {
  int i;
  printf("  ");
  for (i = 0; i < MAX_PAIRS * 2; i++) {
    printf("%2d ", i + 1);
  }
  printf("\n");
  for (i = 0; i < MAX_PAIRS * 2; i++) {
    printf("%2d ", deck[i].value);
  }
  printf("\n");
}

int get_input() {
  int input;
  printf("Enter the number of the card you want to flip: ");
  scanf("%d", &input);
  return input - 1;
}

int check_match(int card1, int card2) {
  if (deck[card1].value == deck[card2].value) {
    deck[card1].is_flipped = 1;
    deck[card2].is_flipped = 1;
    matched_pairs++;
    return 1;
  }
  return 0;
}

void main() {
  int i, input1, input2;

  srand(time(NULL));
  shuffle_deck();

  while (matched_pairs < MAX_PAIRS) {
    turns++;
    print_board();

    input1 = get_input();
    deck[input1].is_flipped = 1;

    print_board();

    input2 = get_input();
    deck[input2].is_flipped = 1;

    if (check_match(input1, input2)) {
      printf("Match found!\n");
    } else {
      printf("No match found.\n");
    }
  }

  printf("Congratulations! You found all the pairs in %d turns.\n", turns);
}