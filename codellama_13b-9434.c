//Code Llama-13B DATASET v1.0 Category: Bingo Simulator ; Style: asynchronous
/* Bingo Simulator */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define NUM_CARDS 5
#define NUM_BINGO_NUMBERS 75
#define NUM_PLAYERS 5

typedef struct {
  int numbers[NUM_BINGO_NUMBERS];
  int marked[NUM_BINGO_NUMBERS];
} Card;

void generate_numbers(Card *card) {
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    card->numbers[i] = i + 1;
    card->marked[i] = 0;
  }
}

void shuffle_numbers(Card *card) {
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    int rand_idx = rand() % NUM_BINGO_NUMBERS;
    int temp = card->numbers[i];
    card->numbers[i] = card->numbers[rand_idx];
    card->numbers[rand_idx] = temp;
  }
}

void print_card(Card *card) {
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    printf("%d ", card->numbers[i]);
  }
  printf("\n");
}

void print_marked_card(Card *card) {
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    if (card->marked[i]) {
      printf("%d ", card->numbers[i]);
    } else {
      printf("  ");
    }
  }
  printf("\n");
}

void mark_number(Card *card, int number) {
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    if (card->numbers[i] == number) {
      card->marked[i] = 1;
      return;
    }
  }
}

int check_bingo(Card *card) {
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    if (card->marked[i]) {
      return 1;
    }
  }
  return 0;
}

void play_game(Card *cards[NUM_PLAYERS]) {
  int drawn_numbers[NUM_BINGO_NUMBERS];
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    drawn_numbers[i] = i + 1;
  }
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    int rand_idx = rand() % NUM_BINGO_NUMBERS;
    int temp = drawn_numbers[i];
    drawn_numbers[i] = drawn_numbers[rand_idx];
    drawn_numbers[rand_idx] = temp;
  }
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    printf("%d ", drawn_numbers[i]);
  }
  printf("\n");
  for (int i = 0; i < NUM_PLAYERS; i++) {
    printf("Player %d's card: \n", i + 1);
    print_card(cards[i]);
    printf("Marked card: \n");
    print_marked_card(cards[i]);
  }
  for (int i = 0; i < NUM_BINGO_NUMBERS; i++) {
    for (int j = 0; j < NUM_PLAYERS; j++) {
      mark_number(cards[j], drawn_numbers[i]);
    }
    for (int j = 0; j < NUM_PLAYERS; j++) {
      if (check_bingo(cards[j])) {
        printf("Player %d has won the game!\n", j + 1);
        return;
      }
    }
  }
  printf("No player has won the game.\n");
}

int main() {
  srand(time(NULL));
  Card cards[NUM_PLAYERS];
  for (int i = 0; i < NUM_PLAYERS; i++) {
    generate_numbers(&cards[i]);
    shuffle_numbers(&cards[i]);
  }
  play_game(cards);
  return 0;
}