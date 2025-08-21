//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alien language dictionary
char *alien_dict[] = {
  "Extraterrestrial", "E.T.", "Alien", "UFO", "Spaceship",
  "Galaxy", "Star", "Planet", "Solar system", "Universe",
  "Life", "Intelligence", "Civilization", "Technology", "Science",
  "Communication", "Language", "Culture", "Belief", "Values",
  "Peace", "War", "Love", "Hate", "Fear",
  "Hope", "Dream", "Imagination", "Creativity", "Wisdom",
  "Knowledge", "Truth", "Beauty", "Goodness", "Happiness",
};

// English language dictionary
char *english_dict[] = {
  "Alien", "UFO", "Spaceship", "Galaxy", "Star",
  "Planet", "Solar system", "Universe", "Life", "Intelligence",
  "Civilization", "Technology", "Science", "Communication", "Language",
  "Culture", "Belief", "Values", "Peace", "War",
  "Love", "Hate", "Fear", "Hope", "Dream",
  "Imagination", "Creativity", "Wisdom", "Knowledge", "Truth",
  "Beauty", "Goodness", "Happiness",
};

// Function to translate an alien word to English
char *alien_to_english(char *alien_word) {
  int i;
  for (i = 0; i < sizeof(alien_dict) / sizeof(char *); i++) {
    if (strcmp(alien_dict[i], alien_word) == 0) {
      return english_dict[i];
    }
  }
  return NULL;
}

// Function to translate an English word to Alien
char *english_to_alien(char *english_word) {
  int i;
  for (i = 0; i < sizeof(english_dict) / sizeof(char *); i++) {
    if (strcmp(english_dict[i], english_word) == 0) {
      return alien_dict[i];
    }
  }
  return NULL;
}

int main() {
  char alien_word[] = "Extraterrestrial";
  char *english_translation;

  english_translation = alien_to_english(alien_word);
  if (english_translation != NULL) {
    printf("English translation: %s\n", english_translation);
  } else {
    printf("No translation found for '%s'\n", alien_word);
  }

  char english_word[] = "Alien";
  char *alien_translation;

  alien_translation = english_to_alien(english_word);
  if (alien_translation != NULL) {
    printf("Alien translation: %s\n", alien_translation);
  } else {
    printf("No translation found for '%s'\n", english_word);
  }

  return 0;
}