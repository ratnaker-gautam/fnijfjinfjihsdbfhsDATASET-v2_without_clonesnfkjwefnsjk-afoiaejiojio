//GEMINI-pro DATASET v1.0 Category: Alien Language Translator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the Romeo and Juliet language
char *romeoJuliet[] = {
    "a", "b", "c", "d", "e", "f", "g", "h", "i", "j",
    "k", "l", "m", "n", "o", "p", "q", "r", "s", "t",
    "u", "v", "w", "x", "y", "z", "!", "?", ".", ",",
    " ", "\n"
};

// Define the Alien language
char *alien[] = {
    "1", "2", "3", "4", "5", "6", "7", "8", "9", "0",
    "!", "?", ".", ",", " ", "\n"
};

// Translate a string from Romeo and Juliet to Alien
char *translateRomeoJulietToAlien(char *str) {
    char *result = malloc(strlen(str) + 1);
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        int index = 0;
        while (strcmp(romeoJuliet[index], str[i]) != 0) {
            index++;
        }
        result[i] = alien[index];
    }
    result[i] = '\0';
    return result;
}

// Translate a string from Alien to Romeo and Juliet
char *translateAlienToRomeoJuliet(char *str) {
    char *result = malloc(strlen(str) + 1);
    int i;
    for (i = 0; str[i] != '\0'; i++) {
        int index = 0;
        while (strcmp(alien[index], str[i]) != 0) {
            index++;
        }
        result[i] = romeoJuliet[index];
    }
    result[i] = '\0';
    return result;
}

// Main function
int main() {
    char *romeoJulietText = "Romeo and Juliet";
    char *alienText = "12 34 56 78 90 !?";

    // Translate Romeo and Juliet to Alien
    char *alienTranslation = translateRomeoJulietToAlien(romeoJulietText);
    printf("Romeo and Juliet in Alien: %s\n", alienTranslation);

    // Translate Alien to Romeo and Juliet
    char *romeoJulietTranslation = translateAlienToRomeoJuliet(alienText);
    printf("Alien in Romeo and Juliet: %s\n", romeoJulietTranslation);

    return 0;
}