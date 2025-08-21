//GEMINI-pro DATASET v1.0 Category: URL Sanitizer ; Style: cheerful
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main() {
  // Let's play a game of URL Sanitizer!
  char url[100];
  printf("Hey there, URL adventurer! Let's sanitize your URL!\n");
  printf("Give me a URL and I'll make it nice and safe!\n");
  scanf("%99s", url);

  int i = 0;
  int sanitized = 0;
  while (url[i] != '\0') {
    if (url[i] == ' ') {
      url[i] = '%';
      url[i + 1] = '2';
      url[i + 2] = '0';
      i += 2;
      sanitized = 1;
    } else if (url[i] == '<') {
      url[i] = '%';
      url[i + 1] = '3';
      url[i + 2] = 'C';
      i += 2;
      sanitized = 1;
    } else if (url[i] == '>') {
      url[i] = '%';
      url[i + 1] = '3';
      url[i + 2] = 'E';
      i += 2;
      sanitized = 1;
    } else if (url[i] == '"') {
      url[i] = '%';
      url[i + 1] = '2';
      url[i + 2] = '2';
      i += 2;
      sanitized = 1;
    } else if (url[i] == '&') {
      url[i] = '%';
      url[i + 1] = '2';
      url[i + 2] = '6';
      i += 2;
      sanitized = 1;
    }
    i++;
  }

  if (sanitized) {
    printf("Yay! Your URL is now safe and sound!\n");
  } else {
    printf("Hmm... Your URL is already squeaky clean!\n");
  }
  printf("Here's your sanitized URL: %s\n", url);
  return 0;
}