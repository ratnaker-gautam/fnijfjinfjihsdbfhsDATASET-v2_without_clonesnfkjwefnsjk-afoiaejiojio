//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  time_t t;
  srand(time(&t));

  // Shuffle the cards
  int card_order[5] = {rand() % 5, rand() % 5, rand() % 5, rand() % 5, rand() % 5};

  // Read the user's question
  char question[100];
  printf("What is your question? ");
  fgets(question, 100, stdin);

  // Interpret the cards
  int card_meaning[5] = {
    card_order[0] * 3 + card_order[1] * 2 + card_order[2] * 1,
    card_order[3] * 3 + card_order[4] * 2
  };

  // Print the answer
  printf("Your answer is: ");
  switch (card_meaning[0]) {
    case 0:
      printf("Yes");
      break;
    case 1:
      printf("No");
      break;
    case 2:
      printf("Maybe");
      break;
  }

  printf(", ");

  switch (card_meaning[1]) {
    case 0:
      printf("Soon");
      break;
    case 1:
      printf("Later");
      break;
    case 2:
      printf("Tomorrow");
      break;
  }

  printf("\n");

  return 0;
}