//Code Llama-13B DATASET v1.0 Category: Spell checking ; Style: cheerful
#include <stdio.h>
#include <string.h>

// Structure to hold a word and its frequency
typedef struct {
  char word[20];
  int freq;
} Word;

// Function to check if a word is spelled correctly
int is_spelled_correctly(char* word) {
  // Initialize an array of 26 characters to represent the 26 letters of the alphabet
  char alphabet[26] = "abcdefghijklmnopqrstuvwxyz";
  // Initialize a variable to keep track of the number of letters in the word
  int num_letters = strlen(word);
  // Initialize a variable to keep track of the number of letters in the alphabet
  int num_alphabet = 26;
  // Initialize a variable to keep track of the number of letters in the word that are not in the alphabet
  int num_non_alphabet = 0;

  // Iterate over each letter in the word
  for (int i = 0; i < num_letters; i++) {
    // Check if the letter is not in the alphabet
    if (strchr(alphabet, word[i]) == NULL) {
      // Increment the number of letters in the word that are not in the alphabet
      num_non_alphabet++;
    }
  }

  // Check if the number of letters in the word that are not in the alphabet is greater than 0
  if (num_non_alphabet > 0) {
    // Return a value indicating that the word is not spelled correctly
    return 0;
  }

  // Return a value indicating that the word is spelled correctly
  return 1;
}

// Main function
int main() {
  // Initialize an array of words to check
  Word words[5] = {{"hello", 1}, {"world", 1}, {"spell", 1}, {"check", 1}, {"program", 1}};
  // Initialize a variable to keep track of the number of words to check
  int num_words = 5;

  // Iterate over each word in the array
  for (int i = 0; i < num_words; i++) {
    // Check if the word is spelled correctly
    if (is_spelled_correctly(words[i].word) == 1) {
      // Print a message indicating that the word is spelled correctly
      printf("The word '%s' is spelled correctly.\n", words[i].word);
    } else {
      // Print a message indicating that the word is not spelled correctly
      printf("The word '%s' is not spelled correctly.\n", words[i].word);
    }
  }

  // Return a value indicating that the program completed successfully
  return 0;
}