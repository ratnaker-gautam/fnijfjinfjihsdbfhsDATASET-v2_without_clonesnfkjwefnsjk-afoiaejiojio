//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NUMBERS 90
#define MAX_CARDS 100

typedef struct {
  int numbers[MAX_NUMBERS];
  int marked[MAX_NUMBERS];
  int num_marked;
} card;

typedef struct {
  int numbers[MAX_NUMBERS];
  int num_numbers;
} bag;

void print_card(card *c) {
  int i;

  for (i = 0; i < MAX_NUMBERS; i++) {
    if (c->marked[i]) {
      printf("X ");
    } else {
      printf("%d ", c->numbers[i]);
    }
  }

  printf("\n");
}

void print_bag(bag *b) {
  int i;

  for (i = 0; i < b->num_numbers; i++) {
    printf("%d ", b->numbers[i]);
  }

  printf("\n");
}

void fill_bag(bag *b) {
  int i;

  for (i = 0; i < MAX_NUMBERS; i++) {
    b->numbers[i] = i + 1;
  }

  b->num_numbers = MAX_NUMBERS;
}

void shuffle_bag(bag *b) {
  int i, j, temp;

  for (i = 0; i < b->num_numbers; i++) {
    j = rand() % b->num_numbers;

    temp = b->numbers[i];
    b->numbers[i] = b->numbers[j];
    b->numbers[j] = temp;
  }
}

void draw_number(bag *b, int *number) {
  *number = b->numbers[b->num_numbers - 1];
  b->num_numbers--;
}

void mark_card(card *c, int number) {
  int i;

  for (i = 0; i < MAX_NUMBERS; i++) {
    if (c->numbers[i] == number) {
      c->marked[i] = 1;
      c->num_marked++;
      break;
    }
  }
}

int check_card(card *c) {
  int i;

  for (i = 0; i < MAX_NUMBERS; i++) {
    if (!c->marked[i]) {
      return 0;
    }
  }

  return 1;
}

int main() {
  int i, j, number;
  card cards[MAX_CARDS];
  bag b;
  int num_cards = 0;
  int num_winners = 0;

  srand(time(NULL));

  fill_bag(&b);
  shuffle_bag(&b);

  while (num_cards < MAX_CARDS) {
    for (i = 0; i < MAX_NUMBERS; i++) {
      cards[num_cards].numbers[i] = rand() % MAX_NUMBERS + 1;
    }

    num_cards++;
  }

  while (num_winners == 0) {
    draw_number(&b, &number);
    printf("Number drawn: %d\n", number);

    for (i = 0; i < num_cards; i++) {
      mark_card(&cards[i], number);

      if (check_card(&cards[i])) {
        num_winners++;

        printf("Card %d wins!\n", i + 1);
        print_card(&cards[i]);
      }
    }
  }

  return 0;
}