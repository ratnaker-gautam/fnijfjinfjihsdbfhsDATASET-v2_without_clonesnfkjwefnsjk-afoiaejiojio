//Gemma-7B DATASET v1.0 Category: Firewall ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 4096

char buffer[BUFFER_SIZE];

void sanitize_input(char **input)
{
  char **ptr = input;
  char **end = ptr + BUFFER_SIZE;

  for (; ptr < end && *ptr != '\0'; ptr++)
  {
    if (*ptr >= 'a' && *ptr <= 'z')
    {
      *ptr = 'a';
    }
    else if (*ptr >= 'A' && *ptr <= 'Z')
    {
      *ptr = 'A';
    }
    else if (*ptr >= '0' && *ptr <= '9')
    {
      *ptr = '0';
    }
    else
    {
      *ptr = '\0';
    }
  }
}

int main()
{
  char *input = NULL;

  printf("Enter your message: ");
  getline(&input, BUFFER_SIZE, stdin);

  sanitize_input(&input);

  printf("Your sanitized message is: ");
  printf("%s", input);

  free(input);

  return 0;
}