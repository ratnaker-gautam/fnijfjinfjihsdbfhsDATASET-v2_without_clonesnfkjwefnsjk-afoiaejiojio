//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: happy
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define MAGIC_NUMBER 7

// Function to check if word is a palindrome
int is_palindrome(const char *word) {
  int i, j;
  for (i = 0, j = strlen(word) - 1; i < j; i++, j--) {
    if (word[i] != word[j]) {
      break;
    }
  }
  return (i == j);
}

// Function to check if word is a correct spelling
int is_correct(const char *word) {
  int i, j;
  for (i = 0, j = 0; word[i] != '\0'; i++) {
    if (word[i] == 'a' && word[j] == 'e') {
      // Special case for "a" and "e"
      j++;
    } else if (word[i] != word[j]) {
      // If the current character is not the same as the previous one,
      // increment the mistake count
      j++;
    }
  }
  return j;
}

// Function to print a happy message
void print_happy_message(const char *word) {
  printf("Yay! You got it right! %s is a %s spelling! \n", word,
         is_palindrome(word) ? "correct" : "incorrect");
}

int main() {
  // Define some magic words
  const char *magic_words[] = {"happy", "unicorn", "rainbow", "smile"};
  int num_magic_words = sizeof(magic_words) / sizeof(magic_words[0]);

  // Loop through the magic words
  for (int i = 0; i < num_magic_words; i++) {
    const char *word = magic_words[i];

    // Check if the word is a palindrome
    if (is_palindrome(word)) {
      printf("Yay! You got it right! %s is a palindrome! \n", word);
    } else {
      // Check if the word is a correct spelling
      int mistakes = is_correct(word);
      if (mistakes == 0) {
        print_happy_message(word);
      } else {
        printf("Oops! You made %d mistakes in %s. Better luck next time! \n",
               mistakes, word);
      }
    }
  }

  return 0;
}