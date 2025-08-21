//GEMINI-pro DATASET v1.0 Category: File handling ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Open the input file
  FILE *input_file = fopen("input.txt", "r");
  if (input_file == NULL) {
    perror("Error opening input file");
    return EXIT_FAILURE;
  }

  // Read the input file into an array of strings
  char lines[MAX_LINES][MAX_LINE_LENGTH];
  int num_lines = 0;
  while (fgets(lines[num_lines], MAX_LINE_LENGTH, input_file) != NULL) {
    num_lines++;
  }
  fclose(input_file);

  // Sort the array of strings
  qsort(lines, num_lines, sizeof(char *), strcmp);

  // Open the output file
  FILE *output_file = fopen("output.txt", "w");
  if (output_file == NULL) {
    perror("Error opening output file");
    return EXIT_FAILURE;
  }

  // Write the sorted array of strings to the output file
  for (int i = 0; i < num_lines; i++) {
    fprintf(output_file, "%s", lines[i]);
  }
  fclose(output_file);

  // Generate a random number
  int random_number = rand() % num_lines;

  // Print the random line from the input file
  printf("Random line: %s", lines[random_number]);

  return EXIT_SUCCESS;
}