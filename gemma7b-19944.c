//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 100

typedef struct Word {
  char *word;
  struct Word *next;
} Word;

Word *insertWord(Word *head, char *word) {
  Word *newWord = malloc(sizeof(Word));
  newWord->word = strdup(word);
  newWord->next = NULL;

  if (head == NULL) {
    head = newWord;
  } else {
    head->next = insertWord(head->next, word);
  }

  return head;
}

int main() {
  Word *words = NULL;

  char *sentence = "This is a sample sentence that may contain spam.";

  // Tokenize the sentence into words
  char *word = strtok(sentence, " ");

  while (word) {
    insertWord(words, word);
    word = strtok(NULL, " ");
  }

  // Create a dictionary of stop words
  char *stopWords[] = {"the", "a", "of", "to", "in", "for", "that", "in", "with", "it", "that"};

  // Remove stop words from the list of words
  for (int i = 0; stopWords[i] != NULL; i++) {
    Word *wordNode = words;

    while (wordNode) {
      if (strcmp(wordNode->word, stopWords[i]) == 0) {
        Word *temp = wordNode;
        wordNode = wordNode->next;
        free(temp);
      } else {
        wordNode = wordNode->next;
      }
    }
  }

  // Print the remaining words
  Word *wordNode = words;

  while (wordNode) {
    printf("%s ", wordNode->word);
    wordNode = wordNode->next;
  }

  return 0;
}