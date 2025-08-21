//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

// Function to calculate the frequency of each word in the log file
void analyze_log(char *log_file) {
  // Open the log file in read mode
  FILE *file = fopen(log_file, "r");
  if (file == NULL) {
    perror("Error opening log file");
    return;
  }

  // Initialize the word frequency array
  char *words[MAX_WORDS];
  int word_frequencies[MAX_WORDS];
  int i = 0;

  // Read each line of the log file
  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    // Tokenize the line into words
    char *token = strtok(line, " ");
    while (token != NULL && i < MAX_WORDS) {
      words[i] = token;
      word_frequencies[i] = 1;
      token = strtok(NULL, " ");
      i++;
    }
  }

  // Calculate the frequency of each word
  for (int j = 0; j < i; j++) {
    word_frequencies[j] = (word_frequencies[j] * 100) / (i - j);
  }

  // Print the results
  for (int j = 0; j < i; j++) {
    printf("%s: %d%%\n", words[j], word_frequencies[j]);
  }

  // Close the log file
  fclose(file);
}

int main() {
  char *log_file = "example.log";
  analyze_log(log_file);
  return 0;
}