//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum number of words to be stored in the hash table
#define MAX_WORDS 10000

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Declare the hash table
struct word_frequency {
  char word[MAX_WORD_LENGTH];
  int frequency;
};

struct word_frequency hash_table[MAX_WORDS];

// Function to initialize the hash table
void init_hash_table() {
  for (int i = 0; i < MAX_WORDS; i++) {
    strcpy(hash_table[i].word, "");
    hash_table[i].frequency = 0;
  }
}

// Function to hash a word
int hash(char *word) {
  int hash_value = 0;

  for (int i = 0; i < strlen(word); i++) {
    hash_value += tolower(word[i]);
  }

  return hash_value % MAX_WORDS;
}

// Function to insert a word into the hash table
void insert(char *word) {
  int index = hash(word);

  // Check if the word is already in the hash table
  if (strcmp(hash_table[index].word, word) == 0) {
    hash_table[index].frequency++;
  } else {
    // Find an empty slot in the hash table
    for (int i = index; i < MAX_WORDS; i++) {
      if (strcmp(hash_table[i].word, "") == 0) {
        strcpy(hash_table[i].word, word);
        hash_table[i].frequency = 1;
        break;
      }
    }
  }
}

// Function to print the hash table
void print_hash_table() {
  for (int i = 0; i < MAX_WORDS; i++) {
    if (strcmp(hash_table[i].word, "") != 0) {
      printf("%s: %d\n", hash_table[i].word, hash_table[i].frequency);
    }
  }
}

int main() {
  // Initialize the hash table
  init_hash_table();

  // Get the input text from the user
  char input[10000];
  printf("Enter the text: ");
  gets(input);

  // Tokenize the input text and insert each word into the hash table
  char *token = strtok(input, " ");
  while (token != NULL) {
    insert(token);
    token = strtok(NULL, " ");
  }

  // Print the hash table
  print_hash_table();

  return 0;
}