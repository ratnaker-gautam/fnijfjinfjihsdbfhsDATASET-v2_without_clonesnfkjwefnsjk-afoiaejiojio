//Code Llama-13B DATASET v1.0 Category: Alien Language Translator ; Style: energetic
// ALIEN LANGUAGE TRANSLATOR
// ENERGETIC STYLE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to translate from English to Alien Language
void englishToAlien(char *sentence) {
  int i;
  for (i = 0; sentence[i] != '\0'; i++) {
    switch (sentence[i]) {
      case 'a':
        sentence[i] = '1';
        break;
      case 'e':
        sentence[i] = '2';
        break;
      case 'i':
        sentence[i] = '3';
        break;
      case 'o':
        sentence[i] = '4';
        break;
      case 'u':
        sentence[i] = '5';
        break;
      default:
        break;
    }
  }
}

// Function to translate from Alien Language to English
void alienToEnglish(char *sentence) {
  int i;
  for (i = 0; sentence[i] != '\0'; i++) {
    switch (sentence[i]) {
      case '1':
        sentence[i] = 'a';
        break;
      case '2':
        sentence[i] = 'e';
        break;
      case '3':
        sentence[i] = 'i';
        break;
      case '4':
        sentence[i] = 'o';
        break;
      case '5':
        sentence[i] = 'u';
        break;
      default:
        break;
    }
  }
}

int main() {
  char sentence[100];
  printf("Enter a sentence to translate: ");
  fgets(sentence, 100, stdin);

  // Remove newline character from the end of the sentence
  sentence[strcspn(sentence, "\n")] = '\0';

  englishToAlien(sentence);
  printf("Translated sentence: %s\n", sentence);

  alienToEnglish(sentence);
  printf("Original sentence: %s\n", sentence);

  return 0;
}