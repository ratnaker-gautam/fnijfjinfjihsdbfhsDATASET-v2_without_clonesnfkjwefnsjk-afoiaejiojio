//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 10000

void loadDictionary(char dictionary[][MAX_WORD_LENGTH], int *wordCount) {
    FILE *file = fopen("dictionary.txt", "r");
    if (!file) {
        fprintf(stderr, "Error: Unable to open dictionary file.\n");
        exit(EXIT_FAILURE);
    }

    *wordCount = 0;
    while (fgets(dictionary[*wordCount], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        dictionary[*wordCount][strcspn(dictionary[*wordCount], "\n")] = 0; 
        (*wordCount)++;
    }
    
    fclose(file);
}

int isWordInDictionary(char *word, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcasecmp(word, dictionary[i]) == 0) {
            return 1; // Word found
        }
    }
    return 0; // Word not found
}

void checkSpelling(char *inputText, char dictionary[][MAX_WORD_LENGTH], int wordCount) {
    char *word = strtok(inputText, " \n");
    int found = 0;

    printf("Checking spelling...\n");
    while (word != NULL) {
        if (!isWordInDictionary(word, dictionary, wordCount)) {
            printf("Misspelled word: %s\n", word);
            found = 1;
        }
        word = strtok(NULL, " \n");
    }

    if (!found) {
        printf("All words are correctly spelled! Thank you for maintaining your dictionary.\n");
    } else {
        printf("Please check the highlighted misspelled words. Your text needs some care!\n");
    }
}

int main() {
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int wordCount;

    loadDictionary(dictionary, &wordCount);

    char inputText[1024];

    printf("Welcome to the C Spell Checker! Please enter your text:\n");
    if (fgets(inputText, sizeof(inputText), stdin) != NULL) {
        checkSpelling(inputText, dictionary, wordCount);
    }

    printf("Thank you for using the C Spell Checker. Your diligent efforts in writing deserve to be recognized!\n");
    return 0;
}