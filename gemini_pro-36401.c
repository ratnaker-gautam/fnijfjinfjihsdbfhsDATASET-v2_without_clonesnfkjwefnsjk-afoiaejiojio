//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: lively
// Welcome to the Alien Language Translator!

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Our Alien Dictionary
typedef struct {
  char alien_char;
  char english_char;
} AlienDictEntry;

// Initialize the Alien Dictionary
AlienDictEntry alien_dict[] = {
  {'α', 'A'}, {'β', 'B'}, {'γ', 'C'}, {'δ', 'D'}, {'ε', 'E'},  
  {'ζ', 'F'}, {'η', 'G'}, {'θ', 'H'}, {'ι', 'I'}, {'κ', 'J'},  
  {'λ', 'K'}, {'μ', 'L'}, {'ν', 'M'}, {'ξ', 'N'}, {'ο', 'O'}, 
  {'π', 'P'}, {'ρ', 'Q'}, {'σ', 'R'}, {'τ', 'S'}, {'υ', 'T'}, 
  {'φ', 'U'}, {'χ', 'V'}, {'ψ', 'W'}, {'ω', 'X'}, {'ϊ', 'Y'}, 
  {'ϋ', 'Z'}, {'ά', 'a'}, {'έ', 'e'}, {'ή', 'i'}, {'ί', 'o'}, 
  {'ό', 'u'}, {'ύ', 'y'}, {'ώ', 'w'}
};

// Functions to translate to and from the Alien language
char *alien_to_english(char *alien_text) {
  int i;
  char *english_text = malloc(strlen(alien_text) + 1);

  for (i = 0; i < strlen(alien_text); i++) {
    int j;
    for (j = 0; j < sizeof(alien_dict) / sizeof(AlienDictEntry); j++) {
      if (alien_text[i] == alien_dict[j].alien_char) {
        english_text[i] = alien_dict[j].english_char;
        break;
      }
    }
    if (j == sizeof(alien_dict) / sizeof(AlienDictEntry)) {
      english_text[i] = '?'; // Unknown character
    }
  }

  english_text[strlen(alien_text)] = '\0';
  return english_text;
}

char *english_to_alien(char *english_text) {
  int i;
  char *alien_text = malloc(strlen(english_text) + 1);

  for (i = 0; i < strlen(english_text); i++) {
    int j;
    for (j = 0; j < sizeof(alien_dict) / sizeof(AlienDictEntry); j++) {
      if (english_text[i] == alien_dict[j].english_char) {
        alien_text[i] = alien_dict[j].alien_char;
        break;
      }
    }
    if (j == sizeof(alien_dict) / sizeof(AlienDictEntry)) {
      alien_text[i] = '?'; // Unknown character
    }
  }

  alien_text[strlen(english_text)] = '\0';
  return alien_text;
}

// Our Alien Language Translator
int main() {
  char input[100];
  int choice;

  printf("Greetings, Earthling! Welcome to the Alien Language Translator.\n");
  printf("Please enter your message:\n");
  fgets(input, sizeof(input), stdin);

  printf("Do you want to translate to or from the Alien language?\n");
  printf("1. English to Alien\n");
  printf("2. Alien to English\n");
  scanf("%d", &choice);

  switch (choice) {
    case 1:
      printf("Here is your message in the Alien language:\n");
      printf("%s\n", english_to_alien(input));
      break;
    case 2:
      printf("Here is your message in English:\n");
      printf("%s\n", alien_to_english(input));
      break;
    default:
      printf("Invalid choice. Please choose either 1 or 2.\n");
  }

  return 0;
}