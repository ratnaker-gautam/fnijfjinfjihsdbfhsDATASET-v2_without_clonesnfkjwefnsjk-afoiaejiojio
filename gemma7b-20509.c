//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_URL_LENGTH 255

void sanitize_url(char *url)
{
  char *p = url;
  char *q = url;
  char ch;

  while (*p)
  {
    ch = *p;

    // Normalize whitespace
    if (isspace(ch))
    {
      *q = '_';
      q++;
    }
    // Strip special characters
    else if (!isalnum(ch) && ch != '-')
    {
      *q = '\0';
    }
    else
    {
      *q = ch;
      q++;
    }

    p++;
  }

  *q = '\0';
}

int main()
{
  char url[MAX_URL_LENGTH];

  printf("Enter a URL: ");
  fgets(url, MAX_URL_LENGTH, stdin);

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}