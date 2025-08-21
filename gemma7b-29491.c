//Gemma-7B DATASET v1.0 Category: User Input Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

void sanitize_input(char *buffer)
{
  char *start = buffer;
  char *end = buffer + MAX_BUFFER_SIZE;

  // Remove leading and trailing whitespace
  while (start < end && *start == ' ')
  {
    start++;
  }

  // Remove trailing whitespace
  while (start < end && *end == ' ')
  {
    end--;
  }

  // Normalize case
  char *p = start;
  while (p <= end)
  {
    *p = tolower(*p);
    p++;
  }

  // Remove special characters
  p = start;
  while (p <= end)
  {
    if (*p >= 0x20 && *p <= 0x2F)
    {
      *p = '_';
    }
    p++;
  }

  // Return sanitized buffer
  return buffer;
}

int main()
{
  char buffer[MAX_BUFFER_SIZE];

  printf("Enter a message: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  sanitize_input(buffer);

  printf("Sanitized message: %s", buffer);

  return 0;
}