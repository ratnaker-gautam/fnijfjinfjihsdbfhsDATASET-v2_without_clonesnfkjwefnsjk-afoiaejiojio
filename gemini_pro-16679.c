//GEMINI-pro DATASET v1.0 Category: Binary Converter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BUF_SIZE 1024

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("Usage: %s <input file> <output file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *input_file = fopen(argv[1], "r");
  if (input_file == NULL) {
    perror("Error opening input file");
    return EXIT_FAILURE;
  }

  FILE *output_file = fopen(argv[2], "w");
  if (output_file == NULL) {
    perror("Error opening output file");
    fclose(input_file);
    return EXIT_FAILURE;
  }

  char buf[MAX_BUF_SIZE];
  while (fgets(buf, MAX_BUF_SIZE, input_file) != NULL) {
    char *endptr;
    long input_number = strtol(buf, &endptr, 10);
    if (*endptr != '\n') {
      printf("Error reading input number from file\n");
      fclose(input_file);
      fclose(output_file);
      return EXIT_FAILURE;
    }

    char binary_buf[33];
    int i = 31;
    while (input_number > 0) {
      binary_buf[i--] = (input_number % 2) + '0';
      input_number /= 2;
    }
    for (; i >= 0; i--) {
      binary_buf[i] = '0';
    }

    fprintf(output_file, "%s\n", binary_buf);
  }

  fclose(input_file);
  fclose(output_file);

  return EXIT_SUCCESS;
}