//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Define the Alien Language alphabet
#define ALIEN_ALPHABET "ABCDEFGHIJKLMNOPQRSTUVWXYZ"

// Define a struct to store the translation table
typedef struct {
    char alienChar;
    char englishChar;
} TranslationTable;

// Initialize the translation table
void initTranslationTable(TranslationTable table[]) {
    int i;
    for (i = 0; i < 26; i++) {
        table[i].alienChar = ALIEN_ALPHABET[i];
        table[i].englishChar = 'A' + i;
    }
}

// Translate a string from Alien Language to English
void translate(char* alienStr, TranslationTable table[]) {
    int len = strlen(alienStr);
    char englishStr[len + 1];
    englishStr[len] = '\0';

    int i;
    for (i = 0; i < len; i++) {
        char alienChar = tolower(alienStr[i]);
        int index = alienChar - 'a';
        if (index >= 0 && index < 26) {
            englishStr[i] = table[index].englishChar;
        } else {
            englishStr[i] = alienStr[i];
        }
    }

    printf("Alien Language: %s\n", alienStr);
    printf("English Language: %s\n", englishStr);
}

// Main function
int main() {
    TranslationTable table[26];
    initTranslationTable(table);

    char alienStr[100];
    printf("Enter a string in Alien Language: ");
    fgets(alienStr, 100, stdin);

    translate(alienStr, table);

    return 0;
}