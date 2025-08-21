//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 256
#define MAX_WORDS 100000

typedef struct trieNode {
  struct trieNode *children[26];
  int isWord;
} trieNode;

trieNode *createTrieNode() {
  trieNode *node = malloc(sizeof(trieNode));
  for (int i = 0; i < 26; i++) {
    node->children[i] = NULL;
  }
  node->isWord = 0;
  return node;
}

void insertWord(trieNode *root, char *word) {
  trieNode *node = root;
  int i;
  for (i = 0; word[i] != '\0'; i++) {
    int index = tolower(word[i]) - 'a';
    if (node->children[index] == NULL) {
      node->children[index] = createTrieNode();
    }
    node = node->children[index];
  }
  node->isWord = 1;
}

int searchWord(trieNode *root, char *word) {
  trieNode *node = root;
  int i;
  for (i = 0; word[i] != '\0'; i++) {
    int index = tolower(word[i]) - 'a';
    if (node->children[index] == NULL) {
      return 0;
    }
    node = node->children[index];
  }
  return node->isWord;
}

void suggestWords(trieNode *root, char *prefix, char *suggestions[], int *count) {
  trieNode *node = root;
  int i;
  for (i = 0; prefix[i] != '\0'; i++) {
    int index = tolower(prefix[i]) - 'a';
    if (node->children[index] == NULL) {
      return;
    }
    node = node->children[index];
  }
  suggestWordsHelper(node, prefix, suggestions, count);
}

void suggestWordsHelper(trieNode *node, char *prefix, char *suggestions[], int *count) {
  if (node->isWord) {
    suggestions[*count] = malloc(strlen(prefix) + 1);
    strcpy(suggestions[*count], prefix);
    (*count)++;
  }
  for (int i = 0; i < 26; i++) {
    if (node->children[i] != NULL) {
      char newPrefix[strlen(prefix) + 2];
      strcpy(newPrefix, prefix);
      newPrefix[strlen(prefix)] = i + 'a';
      newPrefix[strlen(prefix) + 1] = '\0';
      suggestWordsHelper(node->children[i], newPrefix, suggestions, count);
    }
  }
}

int main() {
  trieNode *root = createTrieNode();
  FILE *fp = fopen("dictionary.txt", "r");
  char word[MAX_WORD_LENGTH];
  while (fscanf(fp, "%s", word) != EOF) {
    insertWord(root, word);
  }
  fclose(fp);

  char text[1000];
  printf("Enter some text to check for spelling errors: ");
  gets(text);

  char *words[MAX_WORDS];
  int count = 0;
  char *token = strtok(text, " ");
  while (token != NULL) {
    words[count++] = token;
    token = strtok(NULL, " ");
  }

  for (int i = 0; i < count; i++) {
    if (!searchWord(root, words[i])) {
      printf("The word '%s' is not in the dictionary.\n", words[i]);
      char *suggestions[MAX_WORDS];
      int suggestionCount = 0;
      suggestWords(root, words[i], suggestions, &suggestionCount);
      if (suggestionCount > 0) {
        printf("Did you mean one of these words?\n");
        for (int j = 0; j < suggestionCount; j++) {
          printf("- %s\n", suggestions[j]);
          free(suggestions[j]);
        }
      }
    }
  }

  return 0;
}