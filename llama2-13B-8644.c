//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 26

void spell_check(char *word) {
  int i, j, k, l, m, n;
  char c, d, e, f;
  long long int frequency[MAGIC_NUMBER];
  int correction[MAGIC_NUMBER];

  // Initialize frequency array
  for (i = 0; i < MAGIC_NUMBER; i++) {
    frequency[i] = 0;
  }

  // Iterate through each character of the word
  for (i = 0; i < strlen(word); i++) {
    c = word[i];

    // Increment frequency of current character
    frequency[c - 'a']++;

    // Check for most frequent letter
    if (frequency[c - 'a'] > frequency[MAGIC_NUMBER - 1]) {
      correction[MAGIC_NUMBER - 1] = c;
    }

    // Check for double letters
    for (j = i + 1; j < strlen(word); j++) {
      if (word[j] == c) {
        frequency[c - 'a']++;
        break;
      }
    }
  }

  // Print corrections
  for (i = 0; i < MAGIC_NUMBER; i++) {
    if (correction[i] != '\0') {
      printf("%c%s", correction[i], (i < MAGIC_NUMBER - 1) ? " -> " : "");
    }
  }
}

int main() {
  char word[MAX_LENGTH];

  // Ask user for word
  printf("Enter a word: ");
  fgets(word, MAX_LENGTH, stdin);

  // Spell check the word
  spell_check(word);

  return 0;
}