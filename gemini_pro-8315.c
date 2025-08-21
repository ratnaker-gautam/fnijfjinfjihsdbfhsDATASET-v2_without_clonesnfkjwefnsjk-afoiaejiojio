//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

// Create a node for the trie
struct TrieNode {
  char* word;
  struct TrieNode* children[26];
  int isWord;
};

// Create a new trie node
struct TrieNode* createTrieNode() {
  struct TrieNode* node = malloc(sizeof(struct TrieNode));
  node->word = NULL;
  node->isWord = 0;
  for (int i = 0; i < 26; i++) {
    node->children[i] = NULL;
  }
  return node;
}

// Insert a word into the trie
void insertIntoTrie(struct TrieNode* root, char* word) {
  struct TrieNode* current = root;
  for (int i = 0; i < strlen(word); i++) {
    int index = tolower(word[i]) - 'a';
    if (current->children[index] == NULL) {
      current->children[index] = createTrieNode();
    }
    current = current->children[index];
  }
  current->isWord = 1;
  current->word = word;
}

// Check if a word is in the trie
int isWordInTrie(struct TrieNode* root, char* word) {
  struct TrieNode* current = root;
  for (int i = 0; i < strlen(word); i++) {
    int index = tolower(word[i]) - 'a';
    if (current->children[index] == NULL) {
      return 0;
    }
    current = current->children[index];
  }
  return current->isWord;
}

// Load the dictionary into the trie
void loadDictionary(struct TrieNode* root, char* filename) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    printf("Error opening dictionary file!\n");
    exit(1);
  }

  char word[MAX_WORD_LENGTH];
  while (fscanf(file, "%s", word) != EOF) {
    insertIntoTrie(root, word);
  }

  fclose(file);
}

// Check the spelling of a word
int checkSpelling(struct TrieNode* root, char* word) {
  return isWordInTrie(root, word);
}

// Get suggestions for a misspelled word
void getSuggestions(struct TrieNode* root, char* word, char** suggestions, int* numSuggestions) {
  struct TrieNode* current = root;
  for (int i = 0; i < strlen(word); i++) {
    int index = tolower(word[i]) - 'a';
    if (current->children[index] == NULL) {
      return;
    }
    current = current->children[index];
  }

  // If the word is in the trie, then there are no suggestions
  if (current->isWord) {
    return;
  }

  // Get all the suggestions from the current node
  getSuggestionsHelper(current, word, suggestions, numSuggestions);
}

// Helper function to get all the suggestions from a node
void getSuggestionsHelper(struct TrieNode* root, char* word, char** suggestions, int* numSuggestions) {
  // If the current node is a word, then add it to the suggestions list
  if (root->isWord) {
    suggestions[*numSuggestions] = malloc(strlen(root->word) + 1);
    strcpy(suggestions[*numSuggestions], root->word);
    (*numSuggestions)++;
  }

  // Recursively get all the suggestions from the children of the current node
  for (int i = 0; i < 26; i++) {
    if (root->children[i] != NULL) {
      char newWord[strlen(word) + 2];
      strcpy(newWord, word);
      newWord[strlen(word)] = 'a' + i;
      newWord[strlen(word) + 1] = '\0';
      getSuggestionsHelper(root->children[i], newWord, suggestions, numSuggestions);
    }
  }
}

// Print the suggestions
void printSuggestions(char** suggestions, int numSuggestions) {
  if (numSuggestions == 0) {
    printf("No suggestions found!\n");
  } else {
    printf("Suggestions:\n");
    for (int i = 0; i < numSuggestions; i++) {
      printf("%s\n", suggestions[i]);
      free(suggestions[i]);
    }
  }
}

// Free the trie
void freeTrie(struct TrieNode* root) {
  for (int i = 0; i < 26; i++) {
    if (root->children[i] != NULL) {
      freeTrie(root->children[i]);
    }
  }
  free(root);
}

int main() {
  // Create the root of the trie
  struct TrieNode* root = createTrieNode();

  // Load the dictionary into the trie
  loadDictionary(root, "dictionary.txt");

  // Get the word to check from the user
  char word[MAX_WORD_LENGTH];
  printf("Enter a word to check: ");
  scanf("%s", word);

  // Check the spelling of the word
  int isCorrect = checkSpelling(root, word);

  // Print the results
  if (isCorrect) {
    printf("The word is spelled correctly!\n");
  } else {
    printf("The word is misspelled!\n");

    // Get suggestions for the misspelled word
    char* suggestions[MAX_WORDS];
    int numSuggestions = 0;
    getSuggestions(root, word, suggestions, &numSuggestions);

    // Print the suggestions
    printSuggestions(suggestions, numSuggestions);
  }

  // Free the trie
  freeTrie(root);

  return 0;
}