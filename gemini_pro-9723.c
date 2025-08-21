//GEMINI-pro DATASET v1.0 Category: Searching algorithm ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

int main() {
  char haystack[MAX_STR_LEN];
  char needle[MAX_STR_LEN];
  int haystack_len, needle_len;
  int i, j, found = 0;

  printf("Enter the haystack: ");
  fgets(haystack, MAX_STR_LEN, stdin);
  haystack_len = strlen(haystack);

  printf("Enter the needle: ");
  fgets(needle, MAX_STR_LEN, stdin);
  needle_len = strlen(needle);

  // Check if the needle is longer than the haystack
  if (needle_len > haystack_len) {
    printf("The needle is longer than the haystack! Are you trying to find a whale in a pool?\n");
    return 1;
  }

  // Iterate over the haystack
  for (i = 0; i <= haystack_len - needle_len; i++) {
    // Check if the current character matches the first character of the needle
    if (haystack[i] == needle[0]) {
      // Iterate over the needle
      for (j = 0; j < needle_len; j++) {
        // Check if the current character of the haystack matches the current character of the needle
        if (haystack[i + j] != needle[j]) {
          break;
        }
      }

      // If the loop completed without breaking, the needle was found
      if (j == needle_len) {
        found = 1;
        break;
      }
    }
  }

  // Print the result
  if (found) {
    printf("The needle was found at index %d!\n", i);
  } else {
    printf("The needle was not found. Maybe it's hiding in a sock drawer?\n");
  }

  return 0;
}