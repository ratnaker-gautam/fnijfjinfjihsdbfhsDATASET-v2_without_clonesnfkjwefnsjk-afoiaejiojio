//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 20

typedef struct Word {
  char word[MAX_WORD_LENGTH];
  int frequency;
} Word;

Word words[1000];

int main() {
  // Load the spam words
  loadSpamWords();

  // Analyze the text
  analyzeText();

  // Detect spam
  detectSpam();

  return 0;
}

void loadSpamWords() {
  // Read the spam words from a file
  FILE *fp = fopen("spam_words.txt", "r");
  if (fp == NULL) {
    return;
  }

  // Create a list of spam words
  char word[MAX_WORD_LENGTH];
  int i = 0;
  while (fscanf(fp, "%s", word) != EOF) {
    Word newWord;
    strcpy(newWord.word, word);
    newWord.frequency = 0;
    words[i++] = newWord;
  }

  fclose(fp);
}

void analyzeText() {
  // Get the text to analyze
  char text[10000];
  printf("Enter the text you want to analyze: ");
  fgets(text, 10000, stdin);

  // Tokenize the text
  char *token = strtok(text, " ");

  // Iterate over the tokens
  while (token) {
    // Check if the token is a spam word
    int i = 0;
    for (Word *word = words; word->word[0] != '\0'; i++) {
      if (strcmp(token, word->word) == 0) {
        word->frequency++;
      }
    }

    token = strtok(NULL, " ");
  }
}

void detectSpam() {
  // Set the spam detection threshold
  int threshold = 5;

  // Iterate over the words
  for (Word *word = words; word->word[0] != '\0'; word++) {
    // If the word frequency exceeds the threshold, flag the document as spam
    if (word->frequency > threshold) {
      printf("Document flagged as spam: %s\n", word->word);
    }
  }
}