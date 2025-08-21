//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Function to calculate the number of lines, words, and characters in the input file
void analyze_log(const char *filename) {
  // Open the input file in read mode
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  // Get the file size in bytes
  struct stat file_stats;
  fstat(fileno(file), &file_stats);
  long file_size = file_stats.st_size;

  // Calculate the number of lines, words, and characters in the file
  int line_count = 0;
  int word_count = 0;
  int char_count = 0;
  char line[MAX_LINE_LENGTH];
  char word[MAX_WORD_LENGTH];

  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    // Count the number of lines, words, and characters in the current line
    line_count++;
    word_count = count_words(line);
    char_count = count_chars(line);

    // Print the statistics for the current line
    printf("Line %d: %d words, %d characters\n", line_count, word_count, char_count);
  }

  // Print the final statistics for the entire file
  printf("File contains %d lines, %d words, %ld characters\n", line_count, word_count, file_size);

  // Close the input file
  fclose(file);
}

// Function to count the number of words in a given line
int count_words(char *line) {
  int word_count = 0;
  char *token = strtok(line, " ");
  while (token != NULL) {
    word_count++;
    token = strtok(NULL, " ");
  }
  return word_count;
}

// Function to count the number of characters in a given line
int count_chars(char *line) {
  int char_count = 0;
  for (int i = 0; line[i] != '\0'; i++) {
    char_count++;
  }
  return char_count;
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s <log_file_path>\n", argv[0]);
    return 1;
  }

  analyze_log(argv[1]);
  return 0;
}