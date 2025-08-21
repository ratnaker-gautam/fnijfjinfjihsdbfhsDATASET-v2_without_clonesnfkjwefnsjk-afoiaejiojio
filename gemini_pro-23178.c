//GEMINI-pro DATASET v1.0 Category: QR code generator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 100

// Romeo and Juliet style QR code generator

// The main function
int main(int argc, char *argv[]) {
  // Check if the user has provided an input file
  if (argc < 2) {
    printf("Error: No input file provided.\n");
    return EXIT_FAILURE;
  }

  // Read the input file
  FILE *input = fopen(argv[1], "r");
  if (input == NULL) {
    printf("Error: Could not open input file.\n");
    return EXIT_FAILURE;
  }

  // Create a new QR code
  char qr_code[MAX_SIZE][MAX_SIZE];
  memset(qr_code, ' ', sizeof(qr_code));

  // Read the first line of the input file
  char line[MAX_SIZE];
  fgets(line, MAX_SIZE, input);

  // Get the length of the first line
  int length = strlen(line);

  // Set the size of the QR code
  int size = length + 4;

  // Set the first and last rows of the QR code
  for (int i = 0; i < size; i++) {
    qr_code[0][i] = '■';
    qr_code[size - 1][i] = '■';
  }

  // Set the first and last columns of the QR code
  for (int i = 0; i < size; i++) {
    qr_code[i][0] = '■';
    qr_code[i][size - 1] = '■';
  }

  // Set the message in the QR code
  int index = 2;
  for (int i = 0; i < length; i++) {
    qr_code[index][i + 2] = line[i];
    index++;
  }

  // Print the QR code
  for (int i = 0; i < size; i++) {
    for (int j = 0; j < size; j++) {
      printf("%c", qr_code[i][j]);
    }
    printf("\n");
  }

  // Close the input file
  fclose(input);

  return EXIT_SUCCESS;
}