//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: modular
#include <stdio.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

void sanitize_user_input(char *buffer)
{
  char *p = buffer;
  char *end = buffer + MAX_BUFFER_SIZE;

  // Trim leading and trailing whitespace
  while (p < end && *p == ' ')
  {
    p++;
  }

  // Remove consecutive whitespaces
  while (p < end && *(p + 1) == ' ' && *p != '\0')
  {
    p++;
  }

  // Convert uppercase letters to lowercase
  for (p = buffer; p < end; p++)
  {
    if (*p >= 'A' && *p <= 'Z')
    {
      *p = *p - 'A' + 'a';
    }
  }

  // Remove special characters
  for (p = buffer; p < end; p++)
  {
    if (*p < 'a' || *p > 'z')
    {
      *p = '\0';
    }
  }
}

int main()
{
  char buffer[MAX_BUFFER_SIZE];

  printf("Enter a message: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  sanitize_user_input(buffer);

  printf("Sanitized message: %s", buffer);

  return 0;
}