//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  // Let's start with a bang!
  char *str = "Rise and shine, sleepyheads!";
  printf("Wakey wakey, the string is: %s\n", str);

  // Time to trim the excess! We're on a diet!
  char *trimmed = malloc(strlen(str) + 1);
  strncpy(trimmed, str, strlen(str));
  trimmed[strlen(str)] = '\0';
  printf("Trimmed down and fit: %s\n", trimmed);

  // Now, let's go for a spin and find a substring!
  char *needle = "shine";
  char *found = strstr(str, needle);
  printf("Found the needle in the haystack: %s\n", found);

  // Feeling frisky? Let's do some string comparisons!
  char *str2 = "Rise and shine, sleepyheads!";
  int compare = strcmp(str, str2);
  if (compare == 0) {
    printf("Twinsies! The strings are identical.\n");
  } else {
    printf("Not quite twins. They're like cousins, maybe?\n");
  }

  // Time for a makeover! Let's uppercase that beauty!
  char *upper = malloc(strlen(str) + 1);
  strcpy(upper, str);
  for (int i = 0; i < strlen(str); i++) {
    upper[i] = toupper(upper[i]);
  }
  printf("All caps now: %s\n", upper);

  // Last but not least, let's break it down!
  char *token = strtok(str, " ");
  while (token != NULL) {
    printf("Token: %s\n", token);
    token = strtok(NULL, " ");
  }

  // And now, the grand finale! Freeing up all that memory!
  free(trimmed);
  free(upper);

  return 0;
}