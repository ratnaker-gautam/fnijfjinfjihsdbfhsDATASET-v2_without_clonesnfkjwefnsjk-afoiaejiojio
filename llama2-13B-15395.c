//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_COUNT 100

// Function to count the number of words in a given string
int count_words(char *str) {
  int word_count = 0;
  char *p = str;
  while (*p != '\0') {
    if (*p == ' ' || *p == '\t' || *p == '\n') {
      word_count++;
    }
    p++;
  }
  return word_count;
}

// Function to print the word count for a given file
void print_word_count(char *file_name) {
  FILE *file = fopen(file_name, "r");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }
  char buffer[MAX_LINE_LEN];
  int word_count = 0;
  while (fgets(buffer, MAX_LINE_LEN, file)) {
    word_count += count_words(buffer);
  }
  fclose(file);
  printf("Word count for %s: %d\n", file_name, word_count);
}

int main() {
  // Test the word count function
  char str[] = "Hello World! How are you?";
  printf("Word count for %s: %d\n", str, count_words(str));

  // Test the print_word_count function
  print_word_count("example.txt");

  // Test the print_word_count function with a file that doesn't exist
  print_word_count("nonexistent_file.txt");

  return 0;
}