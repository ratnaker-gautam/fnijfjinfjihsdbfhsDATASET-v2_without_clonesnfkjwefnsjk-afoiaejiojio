//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

void analyze(const char *log_file_name) {
  int i, j;
  char line[MAX_LENGTH];
  char word[MAX_LENGTH];
  int count[MAGIC_NUMBER];
  int frequency[MAGIC_NUMBER];

  // Initialize count and frequency arrays
  for (i = 0; i < MAGIC_NUMBER; i++) {
    count[i] = 0;
    frequency[i] = 0;
  }

  // Read log file line by line
  FILE *file = fopen(log_file_name, "r");
  if (file == NULL) {
    perror("Error opening log file");
    return;
  }
  while (fgets(line, MAX_LENGTH, file) != NULL) {
    // Tokenize line into words
    char *token = strtok(line, " ");
    while (token != NULL && token[0] != '\0') {
      // Check if word is not empty and not a special character
      if (token[0] != '\0' && token[1] != '\0' && token[0] != ' ' && token[0] != '\t') {
        // Get word and its frequency
        word[0] = token[0];
        word[1] = token[1];
        count[word[0] - 'a']++;
        frequency[word[0] - 'a']++;
      }
      token = strtok(NULL, " ");
    }
  }

  // Print analysis
  printf("Log Analysis:\n");
  printf("Most common words:\n");
  for (i = 0; i < MAGIC_NUMBER; i++) {
    if (frequency[i] > 0) {
      printf("%c %d\n", i + 'a', frequency[i]);
    }
  }
  printf("Least common words:\n");
  for (i = MAGIC_NUMBER - 1; i >= 0; i--) {
    if (count[i] > 0) {
      printf("%c %d\n", i + 'a', count[i]);
    }
  }

  fclose(file);
}

int main() {
  analyze("example_log.txt");
  return 0;
}