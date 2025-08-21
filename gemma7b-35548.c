//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: standalone
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 20
#define MAX_SENTENCE_LENGTH 255

char words[MAX_WORDS][MAX_WORDS];
int wordCount = 0;

char sentence[MAX_SENTENCE_LENGTH];
int sentenceLength = 0;

void analyzeSentence() {
  sentenceLength = 0;
  sentence[0] = '\0';

  printf("Enter a sentence: ");
  getline(sentence, MAX_SENTENCE_LENGTH, stdin);

  wordCount = 0;
  words[0][0] = '\0';

  char *token = strtok(sentence, " ");

  while (token) {
    strcpy(words[wordCount], token);
    wordCount++;
    token = strtok(NULL, " ");
  }

  analyzeWords();
}

void analyzeWords() {
  for (int i = 0; i < wordCount; i++) {
    int wordLength = strlen(words[i]);

    if (wordLength > 10) {
      printf("%s is too long.\n", words[i]);
    }

    char firstLetter = words[i][0];

    if (firstLetter >= 'a' && firstLetter <= 'z') {
      printf("%s is a lowercase word.\n", words[i]);
    } else if (firstLetter >= 'A' && firstLetter <= 'Z') {
      printf("%s is an uppercase word.\n", words[i]);
    } else {
      printf("%s is not a word.\n", words[i]);
    }
  }
}

int main() {
  analyzeSentence();

  return 0;
}