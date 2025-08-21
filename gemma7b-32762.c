//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: cheerful
#include <stdio.h>
#include <string.h>

#define MAX_NAME_LENGTH 255

int main()
{
  char name[MAX_NAME_LENGTH] = "";
  int name_length = 0;

  printf("Welcome to the Magical Name Sanitizer!\n");
  printf("Please tell me your name: ");

  // Get the user's name
  name_length = get_name(name);

  // Sanitize the user's name
  sanitize_name(name, name_length);

  // Print the sanitized name
  printf("Your sanitized name is: %s\n", name);

  return 0;
}

int get_name(char *name)
{
  int name_length = 0;

  // Allocate memory for the user's name
  name = (char *)malloc(MAX_NAME_LENGTH);

  // Get the user's name
  name_length = scanf("%s", name);

  // Return the length of the user's name
  return name_length;
}

void sanitize_name(char *name, int name_length)
{
  // Remove all special characters from the user's name
  for (int i = 0; i < name_length; i++)
  {
    if (!isalnum(name[i]))
    {
      name[i] = '_';
    }
  }

  // Normalize the user's name
  name[name_length - 1] = '\0';
}