//Code Llama-13B DATASET v1.0 Category: Text Summarizer ; Style: automated
/*
 * C Text Summarizer Example Program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_SUMMARY_LENGTH 200

int main(int argc, char **argv) {
  // Check for command line arguments
  if (argc != 2) {
    printf("Usage: %s <input_file>\n", argv[0]);
    return 1;
  }

  // Open input file
  FILE *fp = fopen(argv[1], "r");
  if (!fp) {
    printf("Error opening input file: %s\n", argv[1]);
    return 1;
  }

  // Read lines from input file
  char line[MAX_LINE_LENGTH];
  int line_count = 0;
  while (fgets(line, sizeof(line), fp)) {
    line_count++;
  }

  // Calculate summary length
  int summary_length = MAX_SUMMARY_LENGTH;
  if (line_count > MAX_SUMMARY_LENGTH) {
    summary_length = MAX_SUMMARY_LENGTH;
  } else {
    summary_length = line_count;
  }

  // Read lines from input file again
  rewind(fp);
  int i;
  for (i = 0; i < summary_length; i++) {
    fgets(line, sizeof(line), fp);
    printf("%s", line);
  }

  // Close input file
  fclose(fp);

  return 0;
}