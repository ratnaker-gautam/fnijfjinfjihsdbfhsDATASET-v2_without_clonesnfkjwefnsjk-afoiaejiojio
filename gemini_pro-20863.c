//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Initialize the bingo card with empty cells
int bingoCard[5][5];

// Generate a random number between min and max (inclusive)
int randomInt(int min, int max)
{
  return rand() % (max - min + 1) + min;
}

// Generate a random bingo card
void generateBingoCard()
{
  // Initialize the card with empty cells
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      bingoCard[i][j] = 0;
    }
  }

  // Generate a random number for each cell
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      int number;

      // Generate a random number until it is unique
      do {
        number = randomInt(1, 75);
      } while (bingoCard[i][j] == number);

      // Set the cell to the generated number
      bingoCard[i][j] = number;
    }
  }
}

// Print the bingo card
void printBingoCard()
{
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", bingoCard[i][j]);
    }
    printf("\n");
  }
}

// Check if a number is on the bingo card
int checkNumber(int number)
{
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (bingoCard[i][j] == number) {
        return 1;
      }
    }
  }

  return 0;
}

// Check if the bingo card has won
int checkBingo()
{
  // Check for horizontal wins
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (bingoCard[i][j] == -1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check for vertical wins
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (bingoCard[j][i] == -1) {
        count++;
      }
    }
    if (count == 5) {
      return 1;
    }
  }

  // Check for diagonal wins
  int count1 = 0;
  for (int i = 0; i < 5; i++) {
    if (bingoCard[i][i] == -1) {
      count1++;
    }
  }
  if (count1 == 5) {
    return 1;
  }

  int count2 = 0;
  for (int i = 0; i < 5; i++) {
    if (bingoCard[i][4 - i] == -1) {
      count2++;
    }
  }
  if (count2 == 5) {
    return 1;
  }

  return 0;
}

// Play the bingo game
void playBingo()
{
  // Generate a random bingo card
  generateBingoCard();

  // Print the bingo card
  printf("Your bingo card:\n");
  printBingoCard();

  // Get the numbers from the user
  int number;
  printf("Enter a number: ");
  scanf("%d", &number);

  // Check if the number is on the bingo card
  while (number != -1) {
    if (checkNumber(number)) {
      // Mark the number as called
      for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
          if (bingoCard[i][j] == number) {
            bingoCard[i][j] = -1;
          }
        }
      }

      // Print the bingo card
      printf("Your bingo card:\n");
      printBingoCard();

      // Check if the bingo card has won
      if (checkBingo()) {
        printf("You won!\n");
        return;
      }
    } else {
      printf("That number is not on your bingo card.\n");
    }

    // Get the next number from the user
    printf("Enter a number: ");
    scanf("%d", &number);
  }

  // The user entered -1 to quit the game
  printf("Thanks for playing!\n");
}

int main()
{
  // Seed the random number generator
  srand(time(NULL));

  // Play the bingo game
  playBingo();

  return 0;
}