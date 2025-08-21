//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Alien language dictionary
const char *alienDictionary[] = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j", "k", "l", "m", "n", "o", "p", "q", "r", "s", "t", "u", "v", "w", "x", "y", "z",
    "A", "B", "C", "D", "E", "F", "G", "H", "I", "J", "K", "L", "M", "N", "O", "P", "Q", "R", "S", "T", "U", "V", "W", "X", "Y", "Z",
    "0", "1", "2", "3", "4", "5", "6", "7", "8", "9",
    " ", ",", ".", "!", "?", ";", ":", "-", "_", "=", "+", "*", "/", "%", "^", "&", "|", "~", "`", "#", "$", "£", "¥", "€", "∞",
    "♥", "♦", "♣", "♠", "☺", "☻", "☼", "☽", "☾", "★", "☆", "웃", "ㅠ", "ㅜ", "ㅡ", "ㅗ", "ㅏ", "ㅣ", "ㅋ", "ㅌ", "ㅊ", "ㅍ", "ㅎ"
};

// Define the English language dictionary
const char *englishDictionary[] = {
    "a", "bee", "see", "dee", "e", "eff", "gee", "aitch", "eye", "jay", "kay", "ell", "em", "en", "oh", "pee", "cue", "are", "ess", "tee", "ewe", "vee", "double-u", "ex", "why", "zee",
    "A", "Bee", "See", "Dee", "E", "Eff", "Gee", "Aitch", "Eye", "Jay", "Kay", "Ell", "Em", "En", "Oh", "Pee", "Cue", "Are", "Ess", "Tee", "Ewe", "Vee", "Double-u", "Ex", "Why", "Zee",
    "zero", "one", "two", "three", "four", "five", "six", "seven", "eight", "nine",
    "space", "comma", "period", "exclamation mark", "question mark", "semi-colon", "colon", "hyphen", "underscore", "equals sign", "plus sign", "asterisk", "slash", "percent sign", "caret", "ampersand", "vertical bar", "tilde", "backtick", "hash sign", "dollar sign", "pound sign", "yen sign", "euro sign", "infinity sign",
    "heart", "diamond", "club", "spade", "smiley face", "frowning face", "sun", "moon", "crescent moon", "star", "shooting star", "smiling face with open mouth", "sad face with tear", "pouting face", "expressionless face", "anguished face", "open mouth face", "straight face", "grinning face with smiling eyes", "face with tears of joy", "face screaming in fear", "flushed face", "face with stuck-out tongue"
};

// Function to translate an Alien word to English
char *alienToEnglish(char *alienWord) {
    // Allocate memory for the English translation
    char *englishTranslation = (char *)malloc(strlen(alienWord) + 1);
    if (englishTranslation == NULL) {
        return NULL;
    }

    // Translate each character in the Alien word to English
    for (int i = 0; i < strlen(alienWord); i++) {
        for (int j = 0; j < sizeof(alienDictionary) / sizeof(char *); j++) {
            if (strcmp(alienWord[i], alienDictionary[j]) == 0) {
                englishTranslation[i] = englishDictionary[j];
                break;
            }
        }
    }

    // Null-terminate the English translation
    englishTranslation[strlen(alienWord)] = '\0';

    // Return the English translation
    return englishTranslation;
}

// Function to translate an English word to Alien
char *englishToAlien(char *englishWord) {
    // Allocate memory for the Alien translation
    char *alienTranslation = (char *)malloc(strlen(englishWord) + 1);
    if (alienTranslation == NULL) {
        return NULL;
    }

    // Translate each character in the English word to Alien
    for (int i = 0; i < strlen(englishWord); i++) {
        for (int j = 0; j < sizeof(englishDictionary) / sizeof(char *); j++) {
            if (strcmp(englishWord[i], englishDictionary[j]) == 0) {
                alienTranslation[i] = alienDictionary[j];
                break;
            }
        }
    }

    // Null-terminate the Alien translation
    alienTranslation[strlen(englishWord)] = '\0';

    // Return the Alien translation
    return alienTranslation;
}

// Main function
int main() {
    // Get the Alien word to translate
    char *alienWord = "et al";

    // Translate the Alien word to English
    char *englishTranslation = alienToEnglish(alienWord);

    // Print the English translation
    printf("The English translation of \"%s\" is \"%s\".\n", alienWord, englishTranslation);

    // Get the English word to translate
    char *englishWord = "and";

    // Translate the English word to Alien
    char *alienTranslation = englishToAlien(englishWord);

    // Print the Alien translation
    printf("The Alien translation of \"%s\" is \"%s\".\n", englishWord, alienTranslation);

    // Free the allocated memory
    free(englishTranslation);
    free(alienTranslation);

    return 0;
}