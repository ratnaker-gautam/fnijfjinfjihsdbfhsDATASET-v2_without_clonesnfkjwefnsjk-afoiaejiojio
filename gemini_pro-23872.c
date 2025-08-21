//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Dr. Watson's initial statement
  char statement[100] = "Elementary, my dear Watson.";

  // Sherlock Holmes' deduction
  printf("My dear Watson, let us examine the statement:\n");

  // Splitting the statement into words
  char *words[10];
  int numWords = 0;
  char *token = strtok(statement, " ");
  while (token != NULL) {
    words[numWords++] = token;
    token = strtok(NULL, " ");
  }

  // Counting the occurrences of the letter 'e' in each word
  int letterCounts[numWords];
  for (int i = 0; i < numWords; i++) {
    letterCounts[i] = 0;
    for (int j = 0; words[i][j] != '\0'; j++) {
      if (words[i][j] == 'e' || words[i][j] == 'E') {
        letterCounts[i]++;
      }
    }
  }

  // Identifying the word with the most occurrences of 'e'
  int maxCount = 0;
  int maxIndex = 0;
  for (int i = 0; i < numWords; i++) {
    if (letterCounts[i] > maxCount) {
      maxCount = letterCounts[i];
      maxIndex = i;
    }
  }

  // Printing the word with the most occurrences of 'e'
  printf("The word with the most occurrences of 'e' is: %s\n", words[maxIndex]);

  // Calculating the percentage of 'e's in the statement
  int totalLetters = 0;
  for (int i = 0; i < numWords; i++) {
    totalLetters += strlen(words[i]);
  }
  float ePercentage = (float)maxCount / totalLetters * 100;

  // Concluding statement
  printf("It is quite evident, Watson, that this statement contains a remarkably high percentage of 'e's: %.2f%%\n", ePercentage);

  return 0;
}