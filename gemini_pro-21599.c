//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 100

// Function to convert a single word from Alien to English
char *alien_to_english_word(char *alien_word) {
  int i;
  char *english_word = malloc(MAX_WORD_LENGTH * sizeof(char));

  // Translate each character in the Alien word to its corresponding English character
  for (i = 0; i < strlen(alien_word); i++) {
    switch (alien_word[i]) {
      case 'a':
        english_word[i] = 'z';
        break;
      case 'b':
        english_word[i] = 'y';
        break;
      case 'c':
        english_word[i] = 'x';
        break;
      case 'd':
        english_word[i] = 'w';
        break;
      case 'e':
        english_word[i] = 'v';
        break;
      case 'f':
        english_word[i] = 'u';
        break;
      case 'g':
        english_word[i] = 't';
        break;
      case 'h':
        english_word[i] = 's';
        break;
      case 'i':
        english_word[i] = 'r';
        break;
      case 'j':
        english_word[i] = 'q';
        break;
      case 'k':
        english_word[i] = 'p';
        break;
      case 'l':
        english_word[i] = 'o';
        break;
      case 'm':
        english_word[i] = 'n';
        break;
      case 'n':
        english_word[i] = 'm';
        break;
      case 'o':
        english_word[i] = 'l';
        break;
      case 'p':
        english_word[i] = 'k';
        break;
      case 'q':
        english_word[i] = 'j';
        break;
      case 'r':
        english_word[i] = 'i';
        break;
      case 's':
        english_word[i] = 'h';
        break;
      case 't':
        english_word[i] = 'g';
        break;
      case 'u':
        english_word[i] = 'f';
        break;
      case 'v':
        english_word[i] = 'e';
        break;
      case 'w':
        english_word[i] = 'd';
        break;
      case 'x':
        english_word[i] = 'c';
        break;
      case 'y':
        english_word[i] = 'b';
        break;
      case 'z':
        english_word[i] = 'a';
        break;
    }
  }

  // Null-terminate the English word
  english_word[strlen(alien_word)] = '\0';

  return english_word;
}

// Function to convert a sentence from Alien to English
char *alien_to_english_sentence(char *alien_sentence) {
  int i;
  char *english_sentence = malloc(MAX_SENTENCE_LENGTH * sizeof(char));

  // Split the Alien sentence into individual words
  char *alien_words[MAX_SENTENCE_LENGTH];
  int num_words = 0;
  char *token = strtok(alien_sentence, " ");
  while (token != NULL) {
    alien_words[num_words++] = token;
    token = strtok(NULL, " ");
  }

  // Translate each Alien word to its corresponding English word
  for (i = 0; i < num_words; i++) {
    char *english_word = alien_to_english_word(alien_words[i]);
    strcat(english_sentence, english_word);
    free(english_word);
  }

  // Null-terminate the English sentence
  english_sentence[strlen(alien_sentence)] = '\0';

  return english_sentence;
}

int main() {
  char *alien_sentence = "bkgxoyx ymfupx";
  char *english_sentence = alien_to_english_sentence(alien_sentence);

  printf("Alien sentence: %s\n", alien_sentence);
  printf("English sentence: %s\n", english_sentence);

  free(english_sentence);

  return 0;
}