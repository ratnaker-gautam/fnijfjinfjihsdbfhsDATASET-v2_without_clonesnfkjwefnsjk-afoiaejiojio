//Gemma-7B DATASET v1.0 Category: Color Code Converter ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SECRET_KEY "SHHH...IT'S A SECRET KEY"

int main()
{
  char input[1024] = "";
  char output[1024] = "";
  int i = 0;
  int key_index = 0;

  printf("Enter the color code: ");
  fgets(input, 1024, stdin);

  // Paranoia: Validate the input length
  if (strlen(input) != 7)
  {
    printf("Invalid input length. Please try again.\n");
    return 1;
  }

  // Paranoia: Check for invalid characters
  for (i = 0; i < strlen(input); i++)
  {
    if (!((input[i] >= 'a' && input[i] <= 'f') || (input[i] >= 'A' && input[i] <= 'F')))
    {
      printf("Invalid characters. Please try again.\n");
      return 1;
    }
  }

  // Paranoia: Encrypt the input
  for (i = 0; i < strlen(input); i++)
  {
    key_index = (key_index + 1) % strlen(SECRET_KEY);
    output[i] = (input[i] - 'a' + SECRET_KEY[key_index] - 'a') % 26 + 'a';
  }

  // Paranoia: Convert the encrypted output to uppercase
  for (i = 0; i < strlen(output); i++)
  {
    output[i] = toupper(output[i]);
  }

  // Paranoia: Output the converted color code
  printf("The converted color code is: %s\n", output);

  return 0;
}