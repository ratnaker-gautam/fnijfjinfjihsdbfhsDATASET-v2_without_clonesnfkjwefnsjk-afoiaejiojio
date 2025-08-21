//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 50
#define ALIEN_ALPHABET_SIZE 26
#define ENGLISH_ALPHABET_SIZE 26

// Define alien and english alphabets
char alienAlphabet[ALIEN_ALPHABET_SIZE] = {'@', '#', '%', '&', '*', '(', ')', '_', '+', '=', '|', '\\', '/', ';', ':', '<', '>', '?', '!'};
char englishAlphabet[ENGLISH_ALPHABET_SIZE] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};

// Function to translate a single character from English to Alien
int translateCharacter(char englishChar) {
    for (int i = 0; i < ENGLISH_ALPHABET_SIZE; i++) {
        if (tolower(englishAlphabet[i]) == tolower(englishChar)) {
            return i;
        }
    }
    return -1;
}

// Function to check if a given string is a valid English word
int isValidEnglishWord(char* word) {
    int length = strlen(word);
    if (length > MAX_WORD_LEN || length < 1) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!isalpha(word[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to translate an English word to Alien
void translateWord(char* englishWord) {
    int length = strlen(englishWord);
    char alienWord[MAX_WORD_LEN];
    for (int i = 0; i < length; i++) {
        int englishIndex = translateCharacter(tolower(englishWord[i]));
        if (englishIndex < 0) {
            printf("Invalid character %c in word %s\n", englishWord[i], englishWord);
            return;
        }
        alienWord[i] = alienAlphabet[englishIndex];
    }
    printf("The Alien translation of %s is %s\n", englishWord, alienWord);
}

int main() {
    char userInput[100];

    while (1) {
        printf("Enter an English word to translate to Alien (type 'quit' to exit): ");
        fgets(userInput, sizeof(userInput), stdin);
        userInput[strcspn(userInput, "\n")] = '\0';

        if (strcmp(userInput, "quit") == 0) {
            break;
        }

        if (!isValidEnglishWord(userInput)) {
            printf("Invalid English word: %s\n", userInput);
            continue;
        }

        translateWord(userInput);
    }

    return 0;
}