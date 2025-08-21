//GEMINI-pro DATASET v1.0 Category: Periodic Table Quiz ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to print the periodic table
void printTable(int row, int col) {
  // Base case: if we have reached the last row, print the last element and return
  if (row == 8) {
    printf("He\n");
    return;
  }

  // Recursively print the periodic table
  printTable(row + 1, col);

  // Print the current element
  switch (row) {
    case 0:
      printf("H");
      break;
    case 1:
      printf("Li Be");
      break;
    case 2:
      printf("Na Mg");
      break;
    case 3:
      printf("K Ca");
      break;
    case 4:
      printf("Rb Sr");
      break;
    case 5:
      printf("Cs Ba");
      break;
    case 6:
      printf("Fr Ra");
      break;
    case 7:
      printf("Ac Th");
      break;
  }

  // Print the appropriate number of spaces
  for (int i = 0; i < col; i++) {
    printf(" ");
  }
}

// Main function
int main() {
  // Print the periodic table
  printTable(0, 0);

  return 0;
}