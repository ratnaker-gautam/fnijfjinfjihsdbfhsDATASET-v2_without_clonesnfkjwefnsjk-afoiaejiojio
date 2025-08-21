//Gemma-7B DATASET v1.0 Category: Automated Fortune Teller ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
  srand(time(NULL));
  int number_of_cards = rand() % 5 + 1;
  int card_values[number_of_cards];
  for (int i = 0; i < number_of_cards; i++) {
    card_values[i] = rand() % 13 + 1;
  }
  printf("You have drawn %d cards:\n", number_of_cards);
  for (int i = 0; i < number_of_cards; i++) {
    printf("Card %d: %d\n", i + 1, card_values[i]);
  }
  int fortune = 0;
  switch (card_values[0]) {
    case 1:
      fortune = 5;
      break;
    case 2:
      fortune = 10;
      break;
    case 3:
      fortune = 15;
      break;
    case 4:
      fortune = 20;
      break;
    case 5:
      fortune = 25;
      break;
    case 6:
      fortune = 30;
      break;
    case 7:
      fortune = 35;
      break;
    case 8:
      fortune = 40;
      break;
    case 9:
      fortune = 45;
      break;
    case 10:
      fortune = 50;
      break;
  }
  printf("Your fortune is: $%d\n", fortune);
  return 0;
}