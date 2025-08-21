//Gemma-7B DATASET v1.0 Category: URL Sanitizer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_URL_LEN 255

void sanitize_url(char *url)
{
  char *p = url;
  char *start = NULL;
  char *end = NULL;

  // Remove leading and trailing spaces
  while (*p && isspace(*p))
  {
    p++;
  }

  // Find the start of the valid URL
  while (*p && !isspace(*p) && *p != '#')
  {
    start = p;
    p++;
  }

  // Find the end of the valid URL
  end = strchr(start, '#');
  if (end)
  {
    *end = '\0';
  }

  // Replace invalid characters with underscores
  p = start;
  while (*p)
  {
    if (!isalnum(*p) && *p != '-')
    {
      *p = '_';
    }
    p++;
  }

  // Return the sanitized URL
  strcpy(url, start);
}

int main()
{
  char url[MAX_URL_LEN] = "This is a url with invalid characters!#foo";

  sanitize_url(url);

  printf("Sanitized URL: %s\n", url);

  return 0;
}