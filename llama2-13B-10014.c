//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_SIZE 1024*1024

// Function to parse log file and count lines, characters, and words
void log_analysis(char *log_file) {
  int line_count = 0;
  int char_count = 0;
  int word_count = 0;
  size_t line_len = 0;
  size_t char_len = 0;
  char *line = NULL;

  // Open log file and read line by line
  FILE *log_fp = fopen(log_file, "r");
  if (log_fp == NULL) {
    perror("Error opening log file");
    return;
  }

  while (getline(&line, &line_len, log_fp) != -1) {
    // Increment line count and character count
    line_count++;
    char_count += line_len;

    // Split line into words and increment word count
    char *words[5];
    char *p = line;
    int i = 0;
    while ((p = strtok(p, " \t")) != NULL) {
      words[i++] = p;
    }
    word_count += i;

    // Print statistics every 10 lines
    if (line_count % 10 == 0) {
      printf("Line %d: %zu characters, %d words\n", line_count, char_count, word_count);
      char_count = 0;
      word_count = 0;
    }
  }

  // Print final statistics
  if (line_count > 0) {
    printf("Line %d: %zu characters, %d words\n", line_count, char_count, word_count);
  }

  fclose(log_fp);
}

int main(int argc, char *argv[]) {
  if (argc < 2) {
    printf("Usage: %s log_file\n", argv[0]);
    return 1;
  }

  // Analyze log file
  log_analysis(argv[1]);

  return 0;
}