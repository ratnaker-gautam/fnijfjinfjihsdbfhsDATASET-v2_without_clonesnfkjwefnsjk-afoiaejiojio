//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: futuristic
#include <stdio.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct Word {
  char word[20];
  int frequency;
} Word;

Word words[MAX_WORDS];

void insertWord(char *word) {
  int i = 0;
  for (; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {}
  strcpy(words[i].word, word);
  words[i].frequency = 1;
}

void checkWord(char *word) {
  int i = 0;
  for (; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {
    if (strcmp(words[i].word, word) == 0) {
      words[i].frequency++;
      break;
    }
  }
  if (i == MAX_WORDS) {
    insertWord(word);
  }
}

int main() {
  char text[] = "The quick brown fox jumps over the lazy dog.";

  insertWord("The");
  insertWord("quick");
  insertWord("brown");
  insertWord("jumps");
  insertWord("lazy");

  checkWord("The");
  checkWord("Quick");
  checkWord("The");
  checkWord("Quick");

  printf("Word list:");
  for (int i = 0; i < MAX_WORDS && words[i].word[0] != '\0'; i++) {
    printf("\n%s: %d", words[i].word, words[i].frequency);
  }

  return 0;
}