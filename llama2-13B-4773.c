//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_FILE_SIZE 100000
#define MIN_WORD_LENGTH 3
#define MAX_WORD_LENGTH 20

// Function to read a file and count the number of words
int countWords(FILE *file) {
  int wordCount = 0;
  char buffer[100];

  while (fgets(buffer, 100, file) != NULL) {
    // Check if the line is not empty and has at least MIN_WORD_LENGTH characters
    if (strlen(buffer) >= MIN_WORD_LENGTH && buffer[strlen(buffer) - 1] != '\n') {
      wordCount++;
    }
  }

  return wordCount;
}

// Function to read a file and calculate the average word length
double calculateAverageWordLength(FILE *file) {
  int wordCount = 0;
  double totalLength = 0;
  char buffer[100];

  while (fgets(buffer, 100, file) != NULL) {
    // Check if the line is not empty and has at least MIN_WORD_LENGTH characters
    if (strlen(buffer) >= MIN_WORD_LENGTH && buffer[strlen(buffer) - 1] != '\n') {
      wordCount++;
      totalLength += strlen(buffer);
    }
  }

  return totalLength / wordCount;
}

// Function to read a file and calculate the standard deviation of word lengths
double calculateStandardDeviationOfWordLengths(FILE *file) {
  int wordCount = 0;
  double totalLength = 0;
  double averageLength = 0;
  char buffer[100];

  while (fgets(buffer, 100, file) != NULL) {
    // Check if the line is not empty and has at least MIN_WORD_LENGTH characters
    if (strlen(buffer) >= MIN_WORD_LENGTH && buffer[strlen(buffer) - 1] != '\n') {
      wordCount++;
      totalLength += strlen(buffer);
      averageLength += strlen(buffer);
    }
  }

  averageLength /= wordCount;

  double variance = 0;
  for (int i = 0; i < wordCount; i++) {
    variance += pow(strlen(buffer) - averageLength, 2);
  }

  variance /= wordCount;

  return sqrt(variance);
}

int main() {
  // Open a file for reading
  FILE *file = fopen("example.txt", "r");

  // Check if the file was opened successfully
  if (file == NULL) {
    perror("Error opening file");
    return 1;
  }

  // Calculate the number of words in the file
  int wordCount = countWords(file);
  printf("Number of words: %d\n", wordCount);

  // Calculate the average word length
  double averageLength = calculateAverageWordLength(file);
  printf("Average word length: %f\n", averageLength);

  // Calculate the standard deviation of word lengths
  double standardDeviation = calculateStandardDeviationOfWordLengths(file);
  printf("Standard deviation of word lengths: %f\n", standardDeviation);

  // Close the file
  fclose(file);

  return 0;
}