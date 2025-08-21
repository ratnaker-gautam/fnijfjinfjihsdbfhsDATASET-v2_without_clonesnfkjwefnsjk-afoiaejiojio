//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
int num_lines = 0;
int total_words = 0;
int max_word_len = 0;

// Function to parse log file
void parse_log(char *log_file_path) {
  FILE *log_file = fopen(log_file_path, "r");

  if (log_file == NULL) {
    printf("OH NO! Error opening log file %s\n", log_file_path);
    return;
  }

  char line[1024];
  while (fgets(line, sizeof(line), log_file) != NULL) {
    num_lines++;

    // Count words and check for maximum length
    char *words[5];
    char *p = strtok(line, " ");
    int i = 0;
    while (p != NULL && i < 5) {
      words[i++] = p;
      p = strtok(NULL, " ");
    }

    for (int j = 0; j < i; j++) {
      total_words++;
      if (strlen(words[j]) > max_word_len) {
        max_word_len = strlen(words[j]);
      }
    }

    // Print line and word counts
    printf("%d %s\n", num_lines, line);
  }

  fclose(log_file);
}

int main() {
  char *log_file_path = "example.log";
  parse_log(log_file_path);

  printf("Total lines: %d\n", num_lines);
  printf("Total words: %d\n", total_words);
  printf("Max word length: %d\n", max_word_len);

  return 0;
}