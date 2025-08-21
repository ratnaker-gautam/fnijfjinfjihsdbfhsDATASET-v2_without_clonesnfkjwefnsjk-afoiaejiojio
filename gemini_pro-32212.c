//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: Linus Torvalds
#define GIMME_A_TEXT "the tall man with a brown hat walked through the park. the man was carrying a black briefcase. the man stopped to look at a statue. the man continued walking."

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char *summarize(const char *text) {
  char *summary = strdup(text);
  char *ptr;

  // Remove stop words
  ptr = summary;
  while ((ptr = strstr(ptr, "the ")) != NULL) {
    memmove(ptr, ptr + 4, strlen(ptr) - 3);
  }
  while ((ptr = strstr(ptr, "a ")) != NULL) {
    memmove(ptr, ptr + 2, strlen(ptr) - 1);
  }
  while ((ptr = strstr(ptr, "an ")) != NULL) {
    memmove(ptr, ptr + 3, strlen(ptr) - 2);
  }
  while ((ptr = strstr(ptr, "and ")) != NULL) {
    memmove(ptr, ptr + 4, strlen(ptr) - 3);
  }

  // Stem words
  ptr = summary;
  while ((ptr = strstr(ptr, "walking")) != NULL) {
    memmove(ptr, ptr + 3, strlen(ptr) - 2);
  }
  while ((ptr = strstr(ptr, "continued")) != NULL) {
    memmove(ptr, ptr + 5, strlen(ptr) - 4);
  }

  // Remove duplicate words
  ptr = summary;
  while ((ptr = strstr(ptr, "walked")) != NULL) {
    if (ptr != summary && *(ptr - 1) == ' ') {
      memmove(ptr, ptr + 6, strlen(ptr) - 5);
    }
  }

  // Remove punctuation
  ptr = summary;
  while ((ptr = strpbrk(ptr, ".,!?")) != NULL) {
    memmove(ptr, ptr + 1, strlen(ptr));
  }

  // Convert to lowercase
  for (ptr = summary; *ptr != '\0'; ptr++) {
    *ptr = tolower(*ptr);
  }

  return summary;
}

int main(void) {
  char *text = GIMME_A_TEXT;
  char *summary = summarize(text);

  printf("Original text:\n%s\n", text);
  printf("Summary:\n%s\n", summary);

  free(summary);
  return 0;
}