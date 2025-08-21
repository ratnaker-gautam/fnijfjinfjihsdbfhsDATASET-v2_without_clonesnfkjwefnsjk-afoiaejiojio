//Code Llama-13B DATASET v1.0 Category: Periodic Table Quiz ; Style: decentralized
/*
 * Periodic Table Quiz
 *
 * This program generates a periodic table quiz in a decentralized style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ROWS 5
#define NUM_COLUMNS 10

// Structure to represent an element
struct Element {
  char symbol[3];
  char name[15];
  int number;
  int group;
};

// Array of elements
struct Element elements[NUM_ROWS][NUM_COLUMNS];

// Function to initialize the elements array
void initElements() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      elements[i][j].symbol[0] = 'A' + i;
      elements[i][j].symbol[1] = 'a' + j;
      elements[i][j].symbol[2] = '\0';
      elements[i][j].name[0] = 'Element';
      elements[i][j].name[1] = i + 1;
      elements[i][j].name[2] = '\0';
      elements[i][j].number = i * 10 + j + 1;
      elements[i][j].group = (i + 1) * 10 + j + 1;
    }
  }
}

// Function to shuffle the elements array
void shuffleElements() {
  int temp;
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      int row = rand() % NUM_ROWS;
      int col = rand() % NUM_COLUMNS;
      temp = elements[i][j].number;
      elements[i][j].number = elements[row][col].number;
      elements[row][col].number = temp;
      temp = elements[i][j].group;
      elements[i][j].group = elements[row][col].group;
      elements[row][col].group = temp;
    }
  }
}

// Function to display the elements array
void displayElements() {
  for (int i = 0; i < NUM_ROWS; i++) {
    for (int j = 0; j < NUM_COLUMNS; j++) {
      printf("%c%c\t%s\t%d\t%d\n", elements[i][j].symbol[0], elements[i][j].symbol[1], elements[i][j].name, elements[i][j].number, elements[i][j].group);
    }
    printf("\n");
  }
}

int main() {
  initElements();
  shuffleElements();
  displayElements();
  return 0;
}