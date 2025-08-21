//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Alien language dictionary
const char *alien_dict[] = {
    "aa", "bb", "cc", "dd", "ee", "ff", "gg", "hh", "ii", "jj",
    "kk", "ll", "mm", "nn", "oo", "pp", "qq", "rr", "ss", "tt",
    "uu", "vv", "ww", "xx", "yy", "zz", "0", "1", "2", "3", "4",
    "5", "6", "7", "8", "9", "!", "?", ".", ",", " "
};

// English language dictionary
const char *english_dict[] = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j",
    "k", "l", "m", "n", "o", "p", "q", "r", "s", "t",
    "u", "v", "w", "x", "y", "z", "0", "1", "2", "3", "4",
    "5", "6", "7", "8", "9", "!", "?", ".", ",", " "
};

// Translate from alien language to English
char *alien_to_english(char *alien_text) {
    char *english_text = malloc(strlen(alien_text) + 1);
    int i, j;
    for (i = 0; i < strlen(alien_text); i++) {
        for (j = 0; j < sizeof(alien_dict) / sizeof(char *); j++) {
            if (strcmp(alien_text[i], alien_dict[j]) == 0) {
                english_text[i] = english_dict[j];
                break;
            }
        }
    }
    english_text[strlen(alien_text)] = '\0';
    return english_text;
}

// Translate from English to alien language
char *english_to_alien(char *english_text) {
    char *alien_text = malloc(strlen(english_text) + 1);
    int i, j;
    for (i = 0; i < strlen(english_text); i++) {
        for (j = 0; j < sizeof(english_dict) / sizeof(char *); j++) {
            if (strcmp(english_text[i], english_dict[j]) == 0) {
                alien_text[i] = alien_dict[j];
                break;
            }
        }
    }
    alien_text[strlen(english_text)] = '\0';
    return alien_text;
}

int main() {
    char *alien_text = "aaddbbcc";
    char *english_text = "abc";

    printf("Alien text: %s\n", alien_text);
    printf("English translation: %s\n", alien_to_english(alien_text));

    printf("English text: %s\n", english_text);
    printf("Alien translation: %s\n", english_to_alien(english_text));

    return 0;
}