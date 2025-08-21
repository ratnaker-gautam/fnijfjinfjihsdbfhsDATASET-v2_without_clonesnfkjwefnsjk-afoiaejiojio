//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 25

typedef struct Word {
  char *word;
  int frequency;
} Word;

Word words[MAX_WORDS];

pthread_t threads[MAX_WORDS];

void *checkWord(void *arg) {
  Word *word = (Word *)arg;
  char *text = word->word;
  int frequency = word->frequency;

  // Check if the word is in the text
  int found = 0;
  char *ptr = text;
  while (ptr) {
    if (strcmp(ptr, text) == 0) {
      found = 1;
      break;
    }
    ptr++;
  }

  // Update the word's frequency
  if (found) {
    word->frequency++;
  }

  return NULL;
}

int main() {
  // Create and initialize the words array
  for (int i = 0; i < MAX_WORDS; i++) {
    words[i].word = NULL;
    words[i].frequency = 0;
  }

  // Get the text to check
  char text[MAX_WORD_LENGTH];
  printf("Enter text: ");
  fgets(text, MAX_WORD_LENGTH, stdin);

  // Split the text into words
  char *wordPtr = text;
  char word[MAX_WORD_LENGTH];
  int i = 0;
  while (wordPtr) {
    wordPtr = strchr(wordPtr, ' ');
    if (wordPtr) {
      *wordPtr = '\0';
    }
    word[MAX_WORD_LENGTH - 1] = '\0';
    words[i].word = strdup(word);
    i++;
  }

  // Create and start the threads
  for (int i = 0; i < i; i++) {
    pthread_create(&threads[i], NULL, checkWord, &words[i]);
  }

  // Join the threads
  for (int i = 0; i < i; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the results
  for (int i = 0; i < MAX_WORDS; i++) {
    if (words[i].word) {
      printf("%s: %d\n", words[i].word, words[i].frequency);
    }
  }

  return 0;
}