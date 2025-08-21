//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define MAX_LOG_LEN 1024 * 1024

int main(void) {
  char log_file[] = "retro_log.txt";
  char line[MAX_LINE_LEN];
  int line_count = 0;
  int total_words = 0;
  int unique_words = 0;
  int longest_word = 0;
  int shortest_word = 100;

  // Open the log file
  FILE *log_file_ptr = fopen(log_file, "r");
  if (log_file_ptr == NULL) {
    perror("Error opening log file");
    return 1;
  }

  // Read the log file line by line
  while (fgets(line, MAX_LINE_LEN, log_file_ptr) != NULL) {
    // Count the number of words in the line
    int words_in_line = count_words(line);
    line_count += words_in_line;
    total_words += words_in_line;

    // Count the number of unique words
    int i = 0;
    while (i < words_in_line) {
      if (strcmp(line + i, " ") == 0) {
        i++;
        continue;
      }
      unique_words++;
      i += strcspn(line + i, " ");
    }

    // Find the longest and shortest words
    if (strlen(line) > longest_word) {
      longest_word = strlen(line);
    }
    if (strlen(line) < shortest_word) {
      shortest_word = strlen(line);
    }
  }

  // Print out the statistics
  printf("Log File Statistics:\n");
  printf("  Total lines: %d\n", line_count);
  printf("  Total words: %d\n", total_words);
  printf("  Unique words: %d\n", unique_words);
  printf("  Longest word: %d characters\n", longest_word);
  printf("  Shortest word: %d characters\n", shortest_word);

  // Close the log file
  fclose(log_file_ptr);

  return 0;
}

// Helper function to count the number of words in a line
int count_words(char *line) {
  int words = 0;
  int i = 0;
  while (i < strlen(line)) {
    if (strcmp(line + i, " ") == 0) {
      words++;
      i++;
    }
    i++;
  }
  return words;
}