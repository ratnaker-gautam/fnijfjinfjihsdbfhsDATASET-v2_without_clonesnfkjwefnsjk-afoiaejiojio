//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to sanitize a URL
char *sanitize_url(const char *url)
{
  // Check if the URL is valid
  if (url == NULL || strstr(url, "http://") == NULL || strstr(url, "https://") == NULL)
  {
    return NULL;
  }

  // Copy the URL to a new buffer
  char *new_url = malloc(strlen(url) + 1);
  strcpy(new_url, url);

  // Replace all spaces with %20
  for (int i = 0; i < strlen(new_url); i++)
  {
    if (new_url[i] == ' ')
    {
      new_url[i] = '%';
      new_url = realloc(new_url, strlen(new_url) + 2);
      memmove(new_url + i + 1, new_url + i, strlen(new_url) - i);
      new_url[i + 1] = '2';
      new_url[i + 2] = '0';
      i += 2;
    }
  }

  // Replace all special characters with their encoded equivalents
  for (int i = 0; i < strlen(new_url); i++)
  {
    switch (new_url[i])
    {
    case '<':
      new_url[i] = '%';
      new_url = realloc(new_url, strlen(new_url) + 2);
      memmove(new_url + i + 1, new_url + i, strlen(new_url) - i);
      new_url[i + 1] = '3';
      new_url[i + 2] = 'C';
      i += 2;
      break;
    case '>':
      new_url[i] = '%';
      new_url = realloc(new_url, strlen(new_url) + 2);
      memmove(new_url + i + 1, new_url + i, strlen(new_url) - i);
      new_url[i + 1] = '3';
      new_url[i + 2] = 'E';
      i += 2;
      break;
    case '#':
      new_url[i] = '%';
      new_url = realloc(new_url, strlen(new_url) + 2);
      memmove(new_url + i + 1, new_url + i, strlen(new_url) - i);
      new_url[i + 1] = '2';
      new_url[i + 2] = '3';
      i += 2;
      break;
    case '%':
      new_url[i] = '%';
      new_url = realloc(new_url, strlen(new_url) + 2);
      memmove(new_url + i + 1, new_url + i, strlen(new_url) - i);
      new_url[i + 1] = '2';
      new_url[i + 2] = '5';
      i += 2;
      break;
    case '"':
      new_url[i] = '%';
      new_url = realloc(new_url, strlen(new_url) + 2);
      memmove(new_url + i + 1, new_url + i, strlen(new_url) - i);
      new_url[i + 1] = '2';
      new_url[i + 2] = '2';
      i += 2;
      break;
    }
  }

  // Return the sanitized URL
  return new_url;
}

// Function to test the URL sanitizer
int main()
{
  // Test the URL sanitizer
  char *url = "https://www.example.com/page?query=hello world";
  char *sanitized_url = sanitize_url(url);

  // Print the sanitized URL
  printf("Sanitized URL: %s\n", sanitized_url);

  // Free the sanitized URL
  free(sanitized_url);

  return 0;
}