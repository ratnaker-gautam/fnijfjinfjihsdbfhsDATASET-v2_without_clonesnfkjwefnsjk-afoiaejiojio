//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of words in the input text
#define MAX_WORDS 1000

// Define the maximum length of a word in the input text
#define MAX_WORD_LENGTH 20

// Define the structure of a word and its frequency
typedef struct {
  char word[MAX_WORD_LENGTH + 1];
  int frequency;
} WordFrequency;

// Define the structure of the word frequency table
typedef struct {
  WordFrequency words[MAX_WORDS];
  int size;
} WordFrequencyTable;

// Function to initialize the word frequency table
void initWordFrequencyTable(WordFrequencyTable *table) {
  table->size = 0;
}

// Function to add a word to the word frequency table
void addWordToFrequencyTable(WordFrequencyTable *table, char *word) {
  // Check if the word is already in the table
  for (int i = 0; i < table->size; i++) {
    if (strcmp(table->words[i].word, word) == 0) {
      // If the word is already in the table, increment its frequency
      table->words[i].frequency++;
      return;
    }
  }

  // If the word is not in the table, add it to the table
  if (table->size < MAX_WORDS) {
    strcpy(table->words[table->size].word, word);
    table->words[table->size].frequency = 1;
    table->size++;
  }
}

// Function to print the word frequency table
void printWordFrequencyTable(WordFrequencyTable *table) {
  for (int i = 0; i < table->size; i++) {
    printf("%s: %d\n", table->words[i].word, table->words[i].frequency);
  }
}

// Function to count the frequency of words in a text file
void countWordsInTextFile(char *filename) {
  // Open the text file
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    perror("Error opening file");
    return;
  }

  // Initialize the word frequency table
  WordFrequencyTable table;
  initWordFrequencyTable(&table);

  // Read the text file line by line
  char line[1024];
  while (fgets(line, sizeof(line), file)) {
    // Tokenize the line into individual words
    char *word = strtok(line, " ");
    while (word != NULL) {
      // Convert the word to lowercase
      for (int i = 0; i < strlen(word); i++) {
        word[i] = tolower(word[i]);
      }

      // Add the word to the word frequency table
      addWordToFrequencyTable(&table, word);

      // Get the next word
      word = strtok(NULL, " ");
    }
  }

  // Close the text file
  fclose(file);

  // Print the word frequency table
  printWordFrequencyTable(&table);
}

int main() {
  // Get the name of the text file from the user
  char filename[256];
  printf("Enter the name of the text file: ");
  scanf("%s", filename);

  // Count the frequency of words in the text file
  countWordsInTextFile(filename);

  return 0;
}