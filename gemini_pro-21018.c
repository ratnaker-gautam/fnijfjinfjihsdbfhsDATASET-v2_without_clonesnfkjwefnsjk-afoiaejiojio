//GEMINI-pro DATASET v1.0 Category: System administration ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Sherlock's magnifying glass
int magnify(char *str, char *pattern) {
  int lens = strlen(str) - strlen(pattern);
  int found = 0;
  for (int i = 0; i <= lens; i++) {
    if (strncmp(str + i, pattern, strlen(pattern)) == 0) {
      found = 1;
      printf("Magnifying glass has detected a match at index %d.\n", i);
    }
  }
  return found;
}

// Sherlock's deduction engine
int deduce(char *str, char *pattern) {
  if (magnify(str, pattern)) {
    printf("Elementary, my dear Watson! The pattern was found within the text.\n");
    return 1;
  } else {
    printf("Alas, the pattern seems to be elusive. No match found.\n");
    return 0;
  }
}

// Sherlock's main investigation
int main() {
  // Case file
  char *text = "The quick brown fox jumps over the lazy dog.";
  char *pattern = "fox";

  // Initiate the investigation
  printf("Sherlock Holmes begins his investigation...\n");

  // Apply Sherlock's methods
  int result = deduce(text, pattern);

  // Report the findings
  if (result) {
    printf("The case is closed with a successful deduction.\n");
  } else {
    printf("The mystery remains unsolved. The pattern escapes detection.\n");
  }

  // End of investigation
  printf("Sherlock Holmes bows out, leaving the mystery behind.\n");

  return 0;
}