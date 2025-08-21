//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Yay! Our super cool spam detection system is ready to roll!
#define MAX_WORDS 100

typedef struct {
  char *word;
  int count;
} WordFrequency;

int main() {
  // Let's set up our spammy adventure!
  const char *spammyWords[] = {"free", "money", "click", "win", "cash"};
  int numSpammyWords = 5;

  // Oh boy, we're going to analyze a whole bunch of text!
  char text[1000];
  printf("Gimme some text to check for spamminess: ");
  fgets(text, sizeof(text), stdin);

  // Break down the text into individual words, like a linguistic ninja!
  char *words[MAX_WORDS];
  int numWords = 0;
  char *token = strtok(text, " ");
  while (token != NULL) {
    words[numWords++] = token;
    token = strtok(NULL, " ");
  }

  // Now, let's count how many times each word appears in our text.
  WordFrequency wordFrequencies[MAX_WORDS];
  memset(wordFrequencies, 0, sizeof(wordFrequencies));
  for (int i = 0; i < numWords; i++) {
    for (int j = 0; j < numSpammyWords; j++) {
      if (strcmp(words[i], spammyWords[j]) == 0) {
        wordFrequencies[i].word = words[i];
        wordFrequencies[i].count++;
      }
    }
  }

  // Oh no, did we find any spammy words?
  int isSpam = 0;
  for (int i = 0; i < numWords; i++) {
    if (wordFrequencies[i].count > 0) {
      isSpam = 1;
      printf("Aha! Found a spammy word: %s (%d occurrences)\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
  }

  if (isSpam) {
    printf("Bummer, looks like this text is a spam trap!\n");
  } else {
    printf("Yay! This text is spam-free, just like a fresh morning breeze!\n");
  }

  return 0;
}