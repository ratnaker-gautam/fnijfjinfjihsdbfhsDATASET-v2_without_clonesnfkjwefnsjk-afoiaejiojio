//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAX_WORD_LENGTH 256

// Function to generate a random word
char *generate_random_word(void) {
  char word[MAX_WORD_LENGTH];
  int i;

  for (i = 0; i < MAX_WORD_LENGTH; i++) {
    word[i] = 'a' + (rand() % 26);
  }

  return word;
}

// Function to generate a random sentence
char *generate_random_sentence(int sentence_length) {
  char sentence[MAX_LENGTH];
  int i;

  for (i = 0; i < sentence_length; i++) {
    sentence[i] = generate_random_word();
  }

  return sentence;
}

// Function to count the number of vowels in a word
int count_vowels(char *word) {
  int i;
  int vowel_count = 0;

  for (i = 0; i < strlen(word); i++) {
    if (word[i] == 'a' || word[i] == 'e' || word[i] == 'i' || word[i] == 'o' || word[i] == 'u') {
      vowel_count++;
    }
  }

  return vowel_count;
}

// Function to count the number of words in a sentence
int count_words(char *sentence) {
  int word_count = 0;
  int i;

  for (i = 0; i < strlen(sentence); i++) {
    if (sentence[i] == ' ' || sentence[i] == '\n') {
      word_count++;
    }
  }

  return word_count;
}

int main() {
  srand(time(NULL));

  // Generate a random sentence
  char *sentence = generate_random_sentence(20);

  // Print the sentence
  printf("%s\n", sentence);

  // Count the number of vowels in the sentence
  int vowel_count = count_vowels(sentence);
  printf("Vowels: %d\n", vowel_count);

  // Count the number of words in the sentence
  int word_count = count_words(sentence);
  printf("Words: %d\n", word_count);

  // Free the memory allocated for the sentence
  free(sentence);

  return 0;
}