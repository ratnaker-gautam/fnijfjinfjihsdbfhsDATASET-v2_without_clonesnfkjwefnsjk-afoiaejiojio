//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAGIC_WORD "Snorklewhomp"

// Declare a global variable to store the current line number
int current_line = 1;

// Declare a global array to store the lines of the text
char text[MAX_LENGTH][MAX_LENGTH];

// Function to read a line of text from the standard input
void read_line() {
  // Read a line of text from the standard input
  fgets(text[current_line], MAX_LENGTH, stdin);

  // Check if the line is empty
  if (strlen(text[current_line]) == 0) {
    // If the line is empty, increment the line number and read another line
    current_line++;
    read_line();
    return;
  }

  // If the line is not empty, check if it contains the magic word
  if (strstr(text[current_line], MAGIC_WORD) != NULL) {
    // If the line contains the magic word, print a message and increment the line number
    printf("Ooh, you said the magic word! Better be careful...\n");
    current_line++;
  } else {
    // If the line does not contain the magic word, print a warning and increment the line number
    printf("Beware, the Snorklewhomp is watching you...\n");
    current_line++;
  }
}

int main() {
  // Read the standard input and store the lines in the text array
  read_line();

  // Print the contents of the text array
  for (int i = 0; i < current_line; i++) {
    printf("%s\n", text[i]);
  }

  return 0;
}