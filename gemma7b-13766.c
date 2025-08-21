//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: systematic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_URL_LENGTH 256

void sanitize_url(char *url)
{
  char *p = url;
  char *q = url;

  // Normalize case
  while (*p)
  {
    *p = tolower(*p);
    p++;
  }

  // Remove invalid characters
  while (*q)
  {
    if (!isalnum(*q) && *q != '-' && *q != '_')
    {
      *q = '\0';
    }
    else
    {
      q++;
    }
  }

  // Remove duplicate consecutive slashes
  char *r = url;
  char *s = url;
  while (*r)
  {
    if (*s == '/' && *(s + 1) == '/')
    {
      s++;
    }
    else
    {
      r++;
      s = r;
    }
  }

  // Trim trailing slash
  if (url[strlen(url) - 1] == '/')
  {
    url[strlen(url) - 1] = '\0';
  }
}

int main()
{
  char url[MAX_URL_LENGTH] = "This is a sample URL with!special characters$ and a trailing slash/";
  sanitize_url(url);
  printf("%s\n", url);

  return 0;
}