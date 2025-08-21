//GPT-4o-mini DATASET v1.0 Category: Spell checking ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_SIZE 1000
#define MAX_LINE_LENGTH 256
#define TRUE 1
#define FALSE 0

// Function prototypes
void loadDictionary(const char *filename, char dict[][MAX_WORD_LENGTH], int *dictSize);
int isWordInDictionary(const char *word, char dict[][MAX_WORD_LENGTH], int dictSize);
void checkSpelling(FILE *inputFile, char dict[][MAX_WORD_LENGTH], int dictSize);

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <dictionary_file> <input_file>\n", argv[0]);
        return 1;
    }

    const char *dictionaryFile = argv[1];
    const char *inputFile = argv[2];
    
    char dictionary[DICTIONARY_SIZE][MAX_WORD_LENGTH];
    int dictSize = 0;

    loadDictionary(dictionaryFile, dictionary, &dictSize);

    FILE *input = fopen(inputFile, "r");
    if (input == NULL) {
        perror("Unable to open input file");
        return 1;
    }

    checkSpelling(input, dictionary, dictSize);

    fclose(input);
    
    return 0;
}

void loadDictionary(const char *filename, char dict[][MAX_WORD_LENGTH], int *dictSize) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Unable to open dictionary file");
        exit(EXIT_FAILURE);
    }

    while (fgets(dict[*dictSize], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline characters
        dict[*dictSize][strcspn(dict[*dictSize], "\n")] = 0; 
        (*dictSize)++;
        if (*dictSize >= DICTIONARY_SIZE) {
            break;
        }
    }

    fclose(file);
}

int isWordInDictionary(const char *word, char dict[][MAX_WORD_LENGTH], int dictSize) {
    for (int i = 0; i < dictSize; i++) {
        if (strcmp(word, dict[i]) == 0) {
            return TRUE; // Word found
        }
    }
    return FALSE; // Word not found
}

void checkSpelling(FILE *inputFile, char dict[][MAX_WORD_LENGTH], int dictSize) {
    char line[MAX_LINE_LENGTH];
    
    while (fgets(line, sizeof(line), inputFile)) {
        char *token = strtok(line, " ,.-\n");
        while (token != NULL) {
            if (!isWordInDictionary(token, dict, dictSize)) {
                printf("Misspelled: %s\n", token);
            }
            token = strtok(NULL, " ,.-\n");
        }
    }
}