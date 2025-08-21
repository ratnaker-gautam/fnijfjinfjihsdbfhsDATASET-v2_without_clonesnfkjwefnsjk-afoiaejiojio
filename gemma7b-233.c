//Gemma-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: surrealist
// The Surrealist Periodic Table Quiz

#include <stdio.h>
#include <stdlib.h>

// Define the periodic table array
int pt[118][3] = {{0}};

// Create the table header
void printTableHeader() {
  printf("   Group\t\t\t\tSymbol\t\t\tAtomic Number\t\t\tMass Number\n");
  printf("------------------------------------------------------------------------\n");
}

// Print the table data
void printTableData() {
  for (int i = 0; i < 118; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d\t\t\t\t%c\t\t\t%d\t\t\t%d\n", pt[i][j], pt[i][j], pt[i][j], pt[i][j]);
    }
  }
}

// Play the quiz
void playQuiz() {
  int answer;
  printf("Which element has a mass number of 22? ");
  scanf("%d", &answer);

  if (answer == 10) {
    printf("Correct! You have won!\n");
  } else {
    printf("Incorrect. The answer is 10.\n");
  }
}

int main() {
  // Initialize the table
  for (int i = 0; i < 118; i++) {
    for (int j = 0; j < 3; j++) {
      pt[i][j] = rand() % 100;
    }
  }

  // Print the table header
  printTableHeader();

  // Print the table data
  printTableData();

  // Play the quiz
  playQuiz();

  return 0;
}