//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum size of the input buffer
#define MAX_BUFFER_SIZE 1024

// Calculate the checksum of a string
unsigned int calculate_checksum(char *str) {
  unsigned int checksum = 0;
  int i;

  // Iterate over the characters in the string
  for (i = 0; str[i] != '\0'; i++) {
    // Add the ASCII value of the character to the checksum
    checksum += str[i];
  }

  // Return the checksum
  return checksum;
}

// Display the checksum of a string
void display_checksum(char *str, unsigned int checksum) {
  printf("The checksum of the string \"%s\" is %u\n", str, checksum);
}

// Get input from the user
char *get_user_input() {
  char *buffer;
  int buffer_size;

  // Allocate memory for the buffer
  buffer = malloc(MAX_BUFFER_SIZE);
  if (buffer == NULL) {
    fprintf(stderr, "Error: Could not allocate memory for the buffer\n");
    exit(EXIT_FAILURE);
  }

  // Get the input from the user
  printf("Enter a string: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Remove the newline character from the buffer
  buffer[strcspn(buffer, "\n")] = '\0';

  // Return the buffer
  return buffer;
}

// Main function
int main() {
  char *input;
  unsigned int checksum;

  // Get the input from the user
  input = get_user_input();

  // Calculate the checksum of the input
  checksum = calculate_checksum(input);

  // Display the checksum of the input
  display_checksum(input, checksum);

  // Free the memory allocated for the buffer
  free(input);

  return EXIT_SUCCESS;
}