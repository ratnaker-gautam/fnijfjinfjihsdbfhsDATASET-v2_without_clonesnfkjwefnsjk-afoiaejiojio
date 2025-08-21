//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The following are the Alien language's grammar rules. */
/* Comments are in the style of Ken Thompson. */

/* 1. UAY means "hello". */
/* 2. YAY means "goodbye". */
/* 3. QAY means "thank you". */
/* 4. XAY means "you are welcome". */
/* 5. NAy means "no". */
/* 6. AY means "yes". */
/* 7. FAy means "please". */
/* 8. TAy means "excuse me". */
/* 9. WAY means "I am sorry". */
/* 10. ZAY means "I don't understand". */

/* The following function translates a string from Alien language to English. */
char *alien_to_english(char *alien_string) {
  /* Allocate memory for the English translation. */
  char *english_string = malloc(strlen(alien_string) + 1);
  if (english_string == NULL) {
    return NULL;
  }

  /* Copy the Alien language string to the English translation. */
  strcpy(english_string, alien_string);

  /* Replace the Alien language words with their English equivalents. */
  for (int i = 0; i < strlen(english_string); i++) {
    if (english_string[i] == 'U') {
      english_string[i] = 'h';
    } else if (english_string[i] == 'A') {
      english_string[i] = 'e';
    } else if (english_string[i] == 'Y') {
      english_string[i] = 'l';
    } else if (english_string[i] == 'Q') {
      english_string[i] = 't';
    } else if (english_string[i] == 'X') {
      english_string[i] = 'w';
    } else if (english_string[i] == 'N') {
      english_string[i] = 'n';
    } else if (english_string[i] == 'F') {
      english_string[i] = 'p';
    } else if (english_string[i] == 'T') {
      english_string[i] = 'e';
    } else if (english_string[i] == 'W') {
      english_string[i] = 'x';
    } else if (english_string[i] == 'Z') {
      english_string[i] = 'd';
    }
  }

  /* Return the English translation. */
  return english_string;
}

/* The following function translates a string from English to Alien language. */
char *english_to_alien(char *english_string) {
  /* Allocate memory for the Alien language translation. */
  char *alien_string = malloc(strlen(english_string) + 1);
  if (alien_string == NULL) {
    return NULL;
  }

  /* Copy the English string to the Alien language translation. */
  strcpy(alien_string, english_string);

  /* Replace the English words with their Alien language equivalents. */
  for (int i = 0; i < strlen(alien_string); i++) {
    if (alien_string[i] == 'h') {
      alien_string[i] = 'U';
    } else if (alien_string[i] == 'e') {
      alien_string[i] = 'A';
    } else if (alien_string[i] == 'l') {
      alien_string[i] = 'Y';
    } else if (alien_string[i] == 't') {
      alien_string[i] = 'Q';
    } else if (alien_string[i] == 'w') {
      alien_string[i] = 'X';
    } else if (alien_string[i] == 'n') {
      alien_string[i] = 'N';
    } else if (alien_string[i] == 'p') {
      alien_string[i] = 'F';
    } else if (alien_string[i] == 'x') {
      alien_string[i] = 'T';
    } else if (alien_string[i] == 'd') {
      alien_string[i] = 'Z';
    }
  }

  /* Return the Alien language translation. */
  return alien_string;
}

/* The following function tests the alien_to_english and english_to_alien functions. */
void test_alien_language_translator() {
  /* Create a test string in Alien language. */
  char *alien_string = "UAY YAY QAY XAY NAy AY FAy TAy WAY ZAY";

  /* Translate the Alien language string to English. */
  char *english_string = alien_to_english(alien_string);

  /* Print the English translation. */
  printf("English translation: %s\n", english_string);

  /* Free the memory allocated for the English translation. */
  free(english_string);

  /* Create a test string in English. */
  english_string = "Hello goodbye thank you you are welcome no yes please excuse me I am sorry I don't understand";

  /* Translate the English string to Alien language. */
  alien_string = english_to_alien(english_string);

  /* Print the Alien language translation. */
  printf("Alien language translation: %s\n", alien_string);

  /* Free the memory allocated for the Alien language translation. */
  free(alien_string);
}

/* The following is the main function. */
int main() {
  /* Test the alien_language_translator function. */
  test_alien_language_translator();

  return 0;
}