//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: scientific
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_SENTENCE_LENGTH 255

typedef struct Word {
  char word[MAX_WORDS];
  int frequency;
} Word;

Word words[MAX_WORDS];

int main() {
  char sentence[MAX_SENTENCE_LENGTH];
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Tokenize the sentence
  char *token = strtok(sentence, " ");

  // Create a list of words and their frequencies
  int i = 0;
  while (token) {
    Word *word = &words[i];
    strcpy(word->word, token);
    word->frequency = 1;
    i++;
    token = strtok(NULL, " ");
  }

  // Calculate the frequency of each word
  for (i = 0; i < MAX_WORDS; i++) {
    Word *word = &words[i];
    word->frequency = count_word_frequency(word->word, sentence);
  }

  // Print the words and their frequencies
  for (i = 0; i < MAX_WORDS; i++) {
    Word *word = &words[i];
    printf("%s: %d\n", word->word, word->frequency);
  }

  return 0;
}

int count_word_frequency(char *word, char *sentence) {
  int frequency = 0;
  char *token = strtok(sentence, " ");

  while (token) {
    if (strcmp(token, word) == 0) {
      frequency++;
    }
    token = strtok(NULL, " ");
  }

  return frequency;
}