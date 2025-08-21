//GEMINI-pro DATASET v1.0 Category: Spell checking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000

// Declare a hash table to store the words
char *hashTable[MAX_WORDS];

// Initialize the hash table
void initHashTable() {
  for (int i = 0; i < MAX_WORDS; i++) {
    hashTable[i] = NULL;
  }
}

// Insert a word into the hash table
void insertWord(char *word) {
  // Calculate the hash value for the word
  int hashValue = 0;
  for (int i = 0; word[i] != '\0'; i++) {
    hashValue += word[i];
  }

  // Insert the word into the hash table
  hashTable[hashValue % MAX_WORDS] = word;
}

// Check if a word is in the hash table
int isWordInHashTable(char *word) {
  // Calculate the hash value for the word
  int hashValue = 0;
  for (int i = 0; word[i] != '\0'; i++) {
    hashValue += word[i];
  }

  // Check if the word is in the hash table
  return hashTable[hashValue % MAX_WORDS] != NULL;
}

// Spell check a word
int spellCheck(char *word) {
  // Check if the word is in the hash table
  if (isWordInHashTable(word)) {
    return 1;
  } else {
    return 0;
  }
}

// Main function
int main() {
  // Initialize the hash table
  initHashTable();

  // Insert some words into the hash table
  insertWord("hello");
  insertWord("world");
  insertWord("computer");
  insertWord("science");

  // Spell check some words
  printf("%s is spelled correctly: %d\n", "hello", spellCheck("hello"));
  printf("%s is spelled correctly: %d\n", "world", spellCheck("world"));
  printf("%s is spelled correctly: %d\n", "computer", spellCheck("computer"));
  printf("%s is spelled correctly: %d\n", "science", spellCheck("science"));
  printf("%s is spelled correctly: %d\n", "incorrect", spellCheck("incorrect"));

  return 0;
}