//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main()
{
  char url[256];
  printf("Enter a URL: ");
  fgets(url, 256, stdin);

  // Strip leading and trailing spaces
  url[strcspn(url, " \t\n")] = '\0';

  // Convert invalid characters to underscores
  for (int i = 0; url[i] != '\0'; i++)
  {
    if (!isalnum(url[i]) && url[i] != '-')
    {
      url[i] = '_';
    }
  }

  // Remove duplicate underscores
  char *p = url;
  char *q = url;
  while (*p)
  {
    int count = 0;
    while (*q && *q == *p)
    {
      q++;
      count++;
    }
    if (count > 1)
    {
      p = q - 1;
      *p = '_';
    }
    else
    {
      p++;
    }
  }

  // Print sanitized URL
  printf("Sanized URL: %s\n", url);

  return 0;
}