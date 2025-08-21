//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 256

int main()
{
  char buffer[MAX_BUFFER_SIZE];
  char sanitized_url[MAX_BUFFER_SIZE];

  printf("Enter a URL: ");
  fgets(buffer, MAX_BUFFER_SIZE, stdin);

  // Strip all invalid characters
  sanitized_url[0] = '\0';
  char* p = buffer;
  while (*p)
  {
    if (*p >= 'a' && *p <= 'z')
    {
      strcat(sanitized_url, p);
    }
    else if (*p >= 'A' && *p <= 'Z')
    {
      strcat(sanitized_url, p);
    }
    else if (*p >= '0' && *p <= '9')
    {
      strcat(sanitized_url, p);
    }
    else if (*p == '/' || *p == '.' || *p == '-')
    {
      strcat(sanitized_url, p);
    }
    else
    {
      p++;
    }
  }

  // Print the sanitized URL
  if (strlen(sanitized_url) > 0)
  {
    printf("Sanitized URL: %s\n", sanitized_url);
  }
  else
  {
    printf("No valid URL was entered.\n");
  }

  return 0;
}