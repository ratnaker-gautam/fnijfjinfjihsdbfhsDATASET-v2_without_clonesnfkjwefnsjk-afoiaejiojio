//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Global variables
const int MAX_FILE_SIZE = 1024 * 1024; // 1 MB
const int MAX_LINE_LENGTH = 2048; // 2 KB
const char *DEFAULT_EXTENSION = ".txt";

// Function to read a file line by line and print it to the console
void print_file(const char *file_path) {
  FILE *file = fopen(file_path, "r");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
    printf("%s", line);
  }

  fclose(file);
}

// Function to write a file with random data
void write_random_file(const char *file_path) {
  FILE *file = fopen(file_path, "w");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  char random_data[MAX_LINE_LENGTH];
  for (int i = 0; i < 10; i++) {
    srand(time(NULL));
    int random_num = rand() % 100;
    snprintf(random_data, MAX_LINE_LENGTH, "%d", random_num);
    fputs(random_data, file);
    fputc('\n', file);
  }

  fclose(file);
}

int main() {
  // Create a file with random data
  char file_path[] = "/tmp/random_file.txt";
  write_random_file(file_path);

  // Print the file to the console
  print_file(file_path);

  return 0;
}