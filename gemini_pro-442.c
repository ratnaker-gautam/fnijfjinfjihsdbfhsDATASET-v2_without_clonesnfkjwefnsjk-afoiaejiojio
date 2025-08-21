//GEMINI-pro DATASET v1.0 Category: HTML beautifier ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A surrealist HTML beautifier

// The main function
int main(int argc, char *argv[]) {
  // Check the command line arguments
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
    return 1;
  }

  // Open the input file
  FILE *input = fopen(argv[1], "r");
  if (input == NULL) {
    fprintf(stderr, "Error: could not open file %s\n", argv[1]);
    return 1;
  }

  // Read the input file into a string
  char *input_string = NULL;
  size_t input_length = 0;
  getline(&input_string, &input_length, input);

  // Close the input file
  fclose(input);

  // Beautify the input string
  char *output_string = NULL;
  size_t output_length = 0;
  beautify_html(input_string, input_length, &output_string, &output_length);

  // Print the beautified string to the console
  printf("%s", output_string);

  // Free the beautified string
  free(output_string);

  // Exit the program
  return 0;
}

// The HTML beautifier function
void beautify_html(char *input_string, size_t input_length, char **output_string, size_t *output_length) {
  // Allocate memory for the output string
  *output_string = malloc(input_length * 2);
  *output_length = input_length * 2;

  // Initialize the output string
  *output_string[0] = '\0';

  // Iterate over the input string
  for (size_t i = 0; i < input_length; i++) {
    // Get the current character
    char c = input_string[i];

    // Add the current character to the output string
    strncat(*output_string, &c, 1);

    // If the current character is a newline, add two newlines to the output string
    if (c == '\n') {
      strncat(*output_string, "\n\n", 2);
    }
  }
}