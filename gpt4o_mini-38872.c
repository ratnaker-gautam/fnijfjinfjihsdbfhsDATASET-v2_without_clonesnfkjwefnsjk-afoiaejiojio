//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_INPUT_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100

// Structure to hold the Cat language translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char catLanguage[MAX_WORD_LENGTH];
} Translation;

// Function to initialize translations
void initializeTranslations(Translation translations[], int *size) {
    strcpy(translations[0].english, "hello");
    strcpy(translations[0].catLanguage, "meow");
    
    strcpy(translations[1].english, "goodbye");
    strcpy(translations[1].catLanguage, "purr");

    strcpy(translations[2].english, "friend");
    strcpy(translations[2].catLanguage, "hiss");
    
    strcpy(translations[3].english, "food");
    strcpy(translations[3].catLanguage, "mew");
    
    strcpy(translations[4].english, "play");
    strcpy(translations[4].catLanguage, "chirp");

    *size = 5; // Number of translations
}

// Function to translate a word to Cat language
void translateToCat(const char *word, Translation translations[], int size, char *result) {
    for (int i = 0; i < size; i++) {
        if (strcmp(translations[i].english, word) == 0) {
            strcpy(result, translations[i].catLanguage);
            return;
        }
    }
    strcpy(result, "unknown"); // Default case
}

// Function to handle input from the user
void getUserInput(char *input) {
    printf("Enter sentence to translate (type 'exit' to quit): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline character
}

// Function to break the input into words
int breakIntoWords(char *input, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char *token = strtok(input, " ");
    while (token != NULL && count < MAX_WORDS) {
        strcpy(words[count], token);
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

// Function to display the translated output
void displayTranslation(const char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount, Translation translations[], int size) {
    char translatedWord[MAX_WORD_LENGTH];

    printf("Cat Translation: ");
    for (int i = 0; i < wordCount; i++) {
        translateToCat(words[i], translations, size, translatedWord);
        printf("%s ", translatedWord);
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    Translation translations[MAX_WORDS];
    int translationCount;

    initializeTranslations(translations, &translationCount);

    while (1) {
        getUserInput(input);
        
        if (strcmp(input, "exit") == 0) {
            break; // Exit the loop if user types 'exit'
        }

        char words[MAX_WORDS][MAX_WORD_LENGTH];
        int wordCount = breakIntoWords(input, words);
        
        displayTranslation(words, wordCount, translations, translationCount);
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}