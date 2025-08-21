//GEMINI-pro DATASET v1.0 Category: Checksum Calculator ; Style: paranoid
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Define the maximum input string length. */
#define MAX_INPUT_LENGTH 1024

/* Define the paranoid checksum function. */
unsigned int paranoid_checksum(const char *string) {
  /* Check if the string is NULL. */
  if (string == NULL) {
    fprintf(stderr, "Error: The input string is NULL.\n");
    return 0;
  }

  /* Check if the string is empty. */
  if (string[0] == '\0') {
    fprintf(stderr, "Error: The input string is empty.\n");
    return 0;
  }

  /* Check if the string length is greater than the maximum input length. */
  if (strlen(string) > MAX_INPUT_LENGTH) {
    fprintf(stderr, "Error: The input string length is greater than the maximum input length.\n");
    return 0;
  }

  /* Check if the string contains any non-printable characters. */
  for (size_t i = 0; string[i] != '\0'; i++) {
    if (!isprint(string[i])) {
      fprintf(stderr, "Error: The input string contains non-printable characters.\n");
      return 0;
    }
  }

  /* Calculate the paranoid checksum. */
  unsigned int checksum = 0;
  for (size_t i = 0; string[i] != '\0'; i++) {
    checksum += string[i];
  }

  /* Return the paranoid checksum. */
  return checksum;
}

int main(void) {
  /* Get the input string from the user. */
  char input_string[MAX_INPUT_LENGTH];
  printf("Enter the string to calculate the paranoid checksum for: ");
  fgets(input_string, MAX_INPUT_LENGTH, stdin);

  /* Remove the newline character from the input string. */
  input_string[strcspn(input_string, "\n")] = '\0';

  /* Calculate the paranoid checksum. */
  unsigned int checksum = paranoid_checksum(input_string);

  /* Print the paranoid checksum. */
  printf("The paranoid checksum for the string \"%s\" is %u.\n", input_string, checksum);

  return 0;
}