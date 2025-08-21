//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_ALIEN_WORDS 100

// Structure to hold the mapping of English words to Alien words
typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

// Function to initialize the translations
void initializeTranslations(Translation translations[]) {
    strcpy(translations[0].english, "hello");
    strcpy(translations[0].alien, "zog");
    strcpy(translations[1].english, "world");
    strcpy(translations[1].alien, "blorpt");
    strcpy(translations[2].english, "goodbye");
    strcpy(translations[2].alien, "glork");
    strcpy(translations[3].english, "friend");
    strcpy(translations[3].alien, "krang");
    strcpy(translations[4].english, "love");
    strcpy(translations[4].alien, "floop");
    strcpy(translations[5].english, "computer");
    strcpy(translations[5].alien, "gobbletron");
    strcpy(translations[6].english, "alien");
    strcpy(translations[6].alien, "xeno");
}

// Function to convert text to lower case
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to translate a single word from English to Alien
void translateWord(const char *word, Translation translations[], int n) {
    for (int i = 0; i < n; i++) {
        if (strcmp(word, translations[i].english) == 0) {
            printf("%s ", translations[i].alien);
            return;
        }
    }
    // If the word is not found, print the original word
    printf("%s ", word);
}

// Function to translate an entire sentence
void translateSentence(const char *sentence, Translation translations[], int n) {
    char sentenceCopy[MAX_WORD_LENGTH * 10];
    strcpy(sentenceCopy, sentence);
    
    char *word = strtok(sentenceCopy, " ");
    while (word != NULL) {
        translateWord(word, translations, n);
        word = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function
int main() {
    Translation translations[MAX_ALIEN_WORDS];
    initializeTranslations(translations);
    
    char input[MAX_WORD_LENGTH * 10];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence in English to translate it to Alien Language:\n");
    
    while (1) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Remove the newline character from the input
        input[strcspn(input, "\n")] = 0;
        
        if (strcmp(input, "exit") == 0) {
            printf("Exiting the translator. Goodbye!\n");
            break;
        } 
        
        toLowerCase(input);
        translateSentence(input, translations, 7);
    }

    return 0;
}