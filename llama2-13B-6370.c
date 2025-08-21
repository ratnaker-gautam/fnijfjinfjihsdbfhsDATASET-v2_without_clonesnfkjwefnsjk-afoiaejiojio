//LLAMA2-13B DATASET v1.0 Category: Spell checking ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 50

// Function to check if a word is spelled correctly
int is_word_correct(char *word) {
  int i, j;
  for (i = 0; i < strlen(word); i++) {
    if (word[i] == 'e' && (word[i + 1] == 'n' || word[i + 1] == 's')) {
      // Special case for words with 'en' or 'es' endings
      continue;
    }
    if (word[i] == 'a' && (word[i + 1] == 'e' || word[i + 1] == 'o')) {
      // Special case for words with 'ae' or 'ao' endings
      continue;
    }
    if (word[i] == 'c' && (word[i + 1] == 'h' || word[i + 1] == 'sh')) {
      // Special case for words with 'ch' or 'sh' endings
      continue;
    }
    if (word[i] == 'q' && (word[i + 1] == 'u' || word[i + 1] == 'uu')) {
      // Special case for words with 'qu' or 'quu' endings
      continue;
    }
    if (word[i] == 'y' && (word[i + 1] == 'u' || word[i + 1] == 'e')) {
      // Special case for words with 'yu' or 'ye' endings
      continue;
    }
    if (word[i] == 'b' && (word[i + 1] == 'e' || word[i + 1] == 'a')) {
      // Special case for words with 'be' or 'ba' endings
      continue;
    }
    if (word[i] == 'p' && (word[i + 1] == 'l' || word[i + 1] == 'lz')) {
      // Special case for words with 'pl' or 'plz' endings
      continue;
    }
    if (word[i] == 't' && (word[i + 1] == 'o' || word[i + 1] == 'u')) {
      // Special case for words with 'to' or 'tu' endings
      continue;
    }
    // If we reach this point, the word is not spelled correctly
    return 0;
  }
  return 1;
}

// Function to check if a sentence is grammatically correct
int is_sentence_correct(char *sentence) {
  int i, j, k;
  for (i = 0; i < strlen(sentence); i++) {
    if (sentence[i] == ' ' && (sentence[i + 1] == ' ' || sentence[i + 1] == '\n')) {
      // Special case for sentences with multiple spaces
      continue;
    }
    if (sentence[i] == '.' && (sentence[i + 1] == ' ' || sentence[i + 1] == '\n')) {
      // Special case for sentences with dots
      continue;
    }
    if (sentence[i] == '!' && (sentence[i + 1] == ' ' || sentence[i + 1] == '\n')) {
      // Special case for sentences with exclamation marks
      continue;
    }
    if (sentence[i] == '?' && (sentence[i + 1] == ' ' || sentence[i + 1] == '\n')) {
      // Special case for sentences with question marks
      continue;
    }
    if (sentence[i] == ',' && (sentence[i + 1] == ' ' || sentence[i + 1] == '\n')) {
      // Special case for sentences with commas
      continue;
    }
    if (sentence[i] == '\n' && (sentence[i + 1] == '\0')) {
      // Special case for sentences with line breaks
      continue;
    }
    // If we reach this point, the sentence is not grammatically correct
    return 0;
  }
  return 1;
}

int main() {
  char word[MAX_WORD_LENGTH];
  char sentence[MAX_SENTENCE_LENGTH];
  int result;

  // Get the word from the user
  printf("Enter a word: ");
  fgets(word, MAX_WORD_LENGTH, stdin);

  // Check if the word is spelled correctly
  result = is_word_correct(word);
  if (result == 0) {
    printf("Oops, it looks like you spelled %s incorrectly.\n", word);
  } else {
    printf("Great job, %s is spelled correctly!\n", word);
  }

  // Get the sentence from the user
  printf("Enter a sentence: ");
  fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

  // Check if the sentence is grammatically correct
  result = is_sentence_correct(sentence);
  if (result == 0) {
    printf("Oops, it looks like you have a grammatical error in your sentence.\n");
  } else {
    printf("Well done, your sentence is grammatically correct!\n");
  }

  return 0;
}