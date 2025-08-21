//Gemma-7B DATASET v1.0 Category: Word Frequency Counter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1024

typedef struct WordEntry {
  char *word;
  int frequency;
  struct WordEntry *next;
} WordEntry;

WordEntry *insertWord(WordEntry *head, char *word) {
  WordEntry *newEntry = malloc(sizeof(WordEntry));
  newEntry->word = strdup(word);
  newEntry->frequency = 1;
  newEntry->next = NULL;

  if (head == NULL) {
    return newEntry;
  }

  WordEntry *traverse = head;
  while (traverse->next) {
    if (strcmp(traverse->word, word) == 0) {
      traverse->frequency++;
      return head;
    }
    traverse = traverse->next;
  }

  traverse->next = newEntry;
  return head;
}

int main() {
  WordEntry *head = NULL;
  char text[] = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";

  insertWord(head, "The");
  insertWord(head, "quick");
  insertWord(head, "brown");
  insertWord(head, "fox");
  insertWord(head, "jumps");
  insertWord(head, "over");
  insertWord(head, "lazy");
  insertWord(head, "dog");

  printf("Word frequency:\n");
  traverseWordList(head);

  return 0;
}

void traverseWordList(WordEntry *head) {
  WordEntry *traverse = head;
  while (traverse) {
    printf("%s: %d\n", traverse->word, traverse->frequency);
    traverse = traverse->next;
  }
}