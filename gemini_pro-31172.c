//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// bingo card dimensions
#define ROWS 5
#define COLS 5

// player's bingo card
int card[ROWS][COLS];

// array of called numbers
int called[100];
int called_count = 0;

// function to generate a random number
int get_random_number(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// function to check if a number is in the player's bingo card
int number_in_card(int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        return 1;
      }
    }
  }
  return 0;
}

// function to mark a number on the player's bingo card
void mark_number(int number) {
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == number) {
        card[i][j] = -1;
      }
    }
  }
}

// function to check if the player has won bingo
int check_for_bingo() {
  // check for horizontal wins
  for (int i = 0; i < ROWS; i++) {
    int count = 0;
    for (int j = 0; j < COLS; j++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == COLS) {
      return 1;
    }
  }

  // check for vertical wins
  for (int j = 0; j < COLS; j++) {
    int count = 0;
    for (int i = 0; i < ROWS; i++) {
      if (card[i][j] == -1) {
        count++;
      }
    }
    if (count == ROWS) {
      return 1;
    }
  }

  // check for diagonal wins
  int count_diagonal1 = 0;
  int count_diagonal2 = 0;
  for (int i = 0; i < ROWS; i++) {
    if (card[i][i] == -1) {
      count_diagonal1++;
    }
    if (card[i][ROWS - i - 1] == -1) {
      count_diagonal2++;
    }
  }
  if (count_diagonal1 == ROWS || count_diagonal2 == ROWS) {
    return 1;
  }

  // no bingo yet
  return 0;
}

// main function
int main() {
  // seed the random number generator
  srand(time(NULL));

  // generate the player's bingo card
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      int number;
      do {
        number = get_random_number(1, 100);
      } while (number_in_card(number));
      card[i][j] = number;
    }
  }

  // print the player's bingo card
  printf("Your bingo card:\n");
  for (int i = 0; i < ROWS; i++) {
    for (int j = 0; j < COLS; j++) {
      printf("%d ", card[i][j]);
    }
    printf("\n");
  }

  // start the game
  int game_over = 0;
  while (!game_over) {
    // get a random number
    int number = get_random_number(1, 100);

    // check if the number has already been called
    int called_already = 0;
    for (int i = 0; i < called_count; i++) {
      if (called[i] == number) {
        called_already = 1;
        break;
      }
    }

    // if the number has not been called, add it to the called array and mark it on the player's bingo card
    if (!called_already) {
      called[called_count] = number;
      called_count++;
      mark_number(number);

      // check if the player has won
      int bingo = check_for_bingo();
      if (bingo) {
        printf("BINGO! You win!\n");
        game_over = 1;
      } else {
        printf("Number called: %d\n", number);
        printf("Your bingo card:\n");
        for (int i = 0; i < ROWS; i++) {
          for (int j = 0; j < COLS; j++) {
            printf("%d ", card[i][j]);
          }
          printf("\n");
        }
      }
    }
  }

  return 0;
}