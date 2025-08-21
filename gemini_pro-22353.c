//GEMINI-pro DATASET v1.0 Category: Bingo Simulator ; Style: imaginative
// Journey to the Enchanting Bingo Palace

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A mystical grid where numbers dance
int grid[5][5];

// Array of lucky calls from the enigmatic caller
int calls[75];

// Player's grid of dreams
int playerGrid[5][5];

// Function to weave a grid of wonder
void createGrid() {
  srand(time(NULL));
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      grid[i][j] = (rand() % 75) + 1;
    }
  }
}

// Befuddling the calls of fortune
void generateCalls() {
  srand(time(NULL));
  for (int i = 0; i < 75; i++) {
    calls[i] = (rand() % 75) + 1;
  }
}

// Player's grid of aspirations
void createPlayerGrid() {
  printf("Welcome, seeker of fortune! Craft your grid of dreams:\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("Enter a number for cell [%d][%d]: ", i, j);
      scanf("%d", &playerGrid[i][j]);
    }
  }
}

// Unveiling the secrets of the grid
void printGrids() {
  printf("Behold, the grid of destiny:\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", grid[i][j]);
    }
    printf("\n");
  }
  printf("\nAnd your grid of aspirations:\n");
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      printf("%2d ", playerGrid[i][j]);
    }
    printf("\n");
  }
}

// The dance of numbers unfolds
void playBingo() {
  printf("The game of fate begins!\n");
  int callCount = 0;
  while (callCount < 75) {
    int nextCall = calls[callCount++];
    printf("The mesmerizing caller whispers: %d\n", nextCall);
    for (int i = 0; i < 5; i++) {
      for (int j = 0; j < 5; j++) {
        if (grid[i][j] == nextCall) {
          grid[i][j] = -1; // Mark the called number as visited
          if (playerGrid[i][j] == nextCall) {
            playerGrid[i][j] = -1; // Mark the called number in the player's grid
          }
          checkBingo();
        }
      }
    }
  }
}

// Announcing the triumph of victory
void checkBingo() {
  // Check horizontal rows
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (playerGrid[i][j] == -1) {
        count++;
      }
    }
    if (count == 5) {
      printf("BINGO! You have claimed a horizontal line!\n");
    }
  }
  // Check vertical columns
  for (int i = 0; i < 5; i++) {
    int count = 0;
    for (int j = 0; j < 5; j++) {
      if (playerGrid[j][i] == -1) {
        count++;
      }
    }
    if (count == 5) {
      printf("BINGO! You have conquered a vertical column!\n");
    }
  }
  // Check diagonals
  int countDiag1 = 0, countDiag2 = 0;
  for (int i = 0; i < 5; i++) {
    if (playerGrid[i][i] == -1) {
      countDiag1++;
    }
    if (playerGrid[i][4 - i] == -1) {
      countDiag2++;
    }
  }
  if (countDiag1 == 5 || countDiag2 == 5) {
    printf("BINGO! You have mastered a diagonal!\n");
  }
  // Check for full house
  int countFullHouse = 0;
  for (int i = 0; i < 5; i++) {
    for (int j = 0; j < 5; j++) {
      if (playerGrid[i][j] == -1) {
        countFullHouse++;
      }
    }
  }
  if (countFullHouse == 25) {
    printf("BINGO! You have achieved the fabled full house!\n");
  }
}

int main() {
  createGrid();
  generateCalls();
  createPlayerGrid();
  printGrids();
  playBingo();
  return 0;
}