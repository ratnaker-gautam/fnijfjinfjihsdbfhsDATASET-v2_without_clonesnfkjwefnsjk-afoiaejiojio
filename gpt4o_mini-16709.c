//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure to represent a dictionary word
typedef struct {
    char word[50];
} DictionaryWord;

// Max number of words in the dictionary
#define MAX_WORDS 1000

// Function prototypes
void loadDictionary(DictionaryWord dictionary[], int *wordCount);
bool checkSpelling(const char *word, DictionaryWord dictionary[], int wordCount);
void suggestCorrections(const char *word, DictionaryWord dictionary[], int wordCount);
void toLowerCase(char *str);

int main() {
    DictionaryWord dictionary[MAX_WORDS];
    int wordCount = 0;
    
    // Load the dictionary file
    loadDictionary(dictionary, &wordCount);

    char input[50];
    printf("Welcome to the Spell Checker!\n");
    printf("Enter words to check (type 'EXIT' to quit):\n");

    while (true) {
        printf("> ");
        fscanf(stdin, " %49s", input);
        
        toLowerCase(input);
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        if (checkSpelling(input, dictionary, wordCount)) {
            printf("'%s' is spelled correctly!\n", input);
        } else {
            printf("'%s' is spelled incorrectly!\n", input);
            printf("Suggestions: ");
            suggestCorrections(input, dictionary, wordCount);
            printf("\n");
        }
    }
    
    printf("Thank you for using the Spell Checker!\n");
    return 0;
}

// Load the dictionary from a file
void loadDictionary(DictionaryWord dictionary[], int *wordCount) {
    FILE *file = fopen("dictionary.txt", "r");
    if (!file) {
        perror("Could not open dictionary.txt");
        exit(EXIT_FAILURE);
    }

    while (*wordCount < MAX_WORDS && fscanf(file, " %49s", dictionary[*wordCount].word) == 1) {
        toLowerCase(dictionary[*wordCount].word);
        (*wordCount)++;
    }

    fclose(file);
    printf("Loaded %d words from the dictionary.\n", *wordCount);
}

// Check if a word is in the dictionary
bool checkSpelling(const char *word, DictionaryWord dictionary[], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i].word) == 0) {
            return true;
        }
    }
    return false;
}

// Suggest corrections for a misspelled word
void suggestCorrections(const char *word, DictionaryWord dictionary[], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        // Simple edit distance check (only 1 character difference)
        if (abs((int)strlen(dictionary[i].word) - (int)strlen(word)) <= 1) {
            int diffCount = 0;
            // Compare characters
            for (int j = 0; j < strlen(word) && j < strlen(dictionary[i].word); j++) {
                if (word[j] != dictionary[i].word[j]) {
                    diffCount++;
                }
            }
            diffCount += abs((int)strlen(word) - (int)strlen(dictionary[i].word));

            if (diffCount == 1) {
                printf(" - %s", dictionary[i].word);
            }
        }
    }
}

// Convert a string to lowercase
void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}