//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define MAX_DEPTH 5

// Function to search for a word in a list of strings
int search(char *word, char **list, int len) {
  int i, j, depth = 0;
  char *temp = NULL;

  // Check if the word is empty or the list is empty
  if (word[0] == '\0' || list == NULL || len == 0) {
    return -1;
  }

  // Special case: If the word is only one character long,
  // we can search it directly in the list
  if (strlen(word) == 1) {
    for (i = 0; i < len; i++) {
      if (strcmp(word, list[i]) == 0) {
        return i;
      }
    }
    return -1;
  }

  // Initialize the temp variable to point to the current position in the list
  temp = list[0];

  // Loop through the list and search for the word
  for (i = 0; i < len; i++) {
    // If the current character in the word is not found in the list,
    // move to the next character in the word and continue searching
    if (strchr(list[i], word[depth]) == NULL) {
      depth++;
      continue;
    }

    // If the current character in the list is found,
    // check if the next character in the word is also found
    // and if so, return the index of the list
    if (strchr(list[i + 1], word[depth]) != NULL) {
      return i;
    }

    // If the current character in the list is not found,
    // move to the next character in the list and continue searching
    i++;
  }

  // If the word is not found in the list, return -1
  return -1;
}

int main() {
  char *list[] = {"hello", "world", "c++", "program", "example"};
  int len = sizeof(list) / sizeof(char *);

  char word[] = "example";
  int index = search(word, list, len);

  if (index == -1) {
    printf("Word not found in the list.\n");
  } else {
    printf("Word found at index %d.\n", index);
  }

  return 0;
}