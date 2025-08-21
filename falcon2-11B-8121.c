//Falcon2-11B DATASET v1.0 Category: Spell checking ; Style: unmistakable
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

// Function to check if a word is spelled correctly
int isWordSpelledCorrectly(char* word) {
    char* vowels = "aeiouy";
    char* consonants = "bcdfghjklmnpqrstvwxyz";
    int vowelCount = 0;
    int consonantCount = 0;

    for (int i = 0; word[i]!= '\0'; i++) {
        if (isalpha(word[i])) {
            if (vowels[0] == word[i]) {
                vowelCount++;
            } else if (consonants[0] == word[i]) {
                consonantCount++;
            }
        }
    }

    return vowelCount > 1 && consonantCount > 1;
}

// Function to check if a string is spelled correctly
int isStringSpelledCorrectly(char* string) {
    int stringLength = strlen(string);
    for (int i = 0; i < stringLength; i++) {
        if (!isalpha(string[i])) {
            return 0;
        }
    }

    for (int i = 0; i < stringLength - 1; i++) {
        if (isWordSpelledCorrectly(string + i) == 0) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char* string = "Hello World!";
    if (isStringSpelledCorrectly(string)) {
        printf("The string is spelled correctly.\n");
    } else {
        printf("The string is not spelled correctly.\n");
    }

    return 0;
}