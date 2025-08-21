//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"
#define WORD_COUNT 1000

// Function to load dictionary into memory
void loadDictionary(char *dictionary[], int *wordCount) {
    FILE *file = fopen(DICTIONARY_FILE, "r");
    if (file == NULL) {
        printf("Error loading dictionary file.\n");
        exit(1);
    }

    char line[MAX_WORD_LENGTH];
    int count = 0;
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL && count < WORD_COUNT) {
        line[strcspn(line, "\n")] = '\0'; // Remove newline character from end of line
        dictionary[count] = strdup(line); // Add word to dictionary array
        count++;
    }
    fclose(file);

    *wordCount = count;
}

// Function to check if a word is in the dictionary
bool isWordInDictionary(char *word, char *dictionary[], int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        if (strcmp(word, dictionary[i]) == 0) {
            return true;
        }
    }
    return false;
}

// Function to suggest corrections for a misspelled word
void suggestCorrections(char *word) {
    char correctedWord[MAX_WORD_LENGTH];
    int correctionCount = 0;

    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            correctedWord[i] = toupper(word[i]);
        } else {
            correctedWord[i] = word[i];
        }
    }

    printf("Did you mean:\n");
    for (int i = 0; i < strlen(correctedWord); i++) {
        for (int j = 0; j < strlen(correctedWord); j++) {
            if (i!= j) {
                strcpy(correctedWord, correctedWord);
                strcpy(&correctedWord[i], &correctedWord[j]);
                printf("%s\n", correctedWord);
                correctionCount++;
            }
        }
    }

    if (correctionCount == 0) {
        printf("No suggestions found.\n");
    }
}

int main() {
    char word[MAX_WORD_LENGTH];
    char dictionary[WORD_COUNT][MAX_WORD_LENGTH];
    int wordCount;

    loadDictionary(dictionary, &wordCount);

    printf("Enter a word to check:\n");
    scanf("%s", word);

    if (isWordInDictionary(word, dictionary, wordCount)) {
        printf("%s is spelled correctly.\n", word);
    } else {
        suggestCorrections(word);
    }

    return 0;
}