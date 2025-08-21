//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: futuristic
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main()
{
  char input_buffer[MAX_BUFFER_SIZE] = "";
  int input_length = 0;

  printf("Enter a message: ");

  // Get the user input
  fgets(input_buffer, MAX_BUFFER_SIZE, stdin);

  // Strip the newline character from the end of the input
  input_length = strlen(input_buffer);
  if (input_length > 0 && input_buffer[input_length - 1] == '\n')
  {
    input_buffer[input_length - 1] = '\0';
  }

  // Sanitize the input
  char sanitized_input[MAX_BUFFER_SIZE] = "";
  int sanitized_length = 0;
  for (int i = 0; i < input_length; i++)
  {
    // Convert all uppercase letters to lowercase
    if (input_buffer[i] >= 'A' && input_buffer[i] <= 'Z')
    {
      input_buffer[i] += 32;
    }

    // Remove all special characters
    if (input_buffer[i] < 'a' || input_buffer[i] > 'z')
    {
      input_buffer[i] = '\0';
    }

    // Append the sanitized character to the output buffer
    if (sanitized_length + 1 < MAX_BUFFER_SIZE)
    {
      sanitized_input[sanitized_length++] = input_buffer[i];
    }
  }

  // Print the sanitized input
  printf("Sanitized message: %s\n", sanitized_input);

  return 0;
}