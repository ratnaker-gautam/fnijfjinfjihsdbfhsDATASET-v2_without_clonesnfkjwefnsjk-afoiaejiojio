//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_SIZE 256
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

typedef struct {
    char *words[MAX_WORDS];
    int count;
} WordArray;

void initializeWordArray(WordArray *wordArray) {
    wordArray->count = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        wordArray->words[i] = NULL;
    }
}

void freeWordArray(WordArray *wordArray) {
    for (int i = 0; i < wordArray->count; i++) {
        free(wordArray->words[i]);
    }
}

void inputString(char *input, size_t size) {
    printf("Enter a string (max %zu characters): ", size);
    fgets(input, size, stdin);
    input[strcspn(input, "\n")] = 0; // Remove the newline character
}

void splitStringToWords(char *input, WordArray *wordArray) {
    char *token = strtok(input, " ");
    while (token != NULL && wordArray->count < MAX_WORDS) {
        wordArray->words[wordArray->count] = malloc(strlen(token) + 1);
        if (wordArray->words[wordArray->count] == NULL) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(1);
        }
        strcpy(wordArray->words[wordArray->count], token);
        wordArray->count++;
        token = strtok(NULL, " ");
    }
}

void printWords(WordArray *wordArray) {
    printf("Extracted words:\n");
    for (int i = 0; i < wordArray->count; i++) {
        printf("[%d]: %s\n", i + 1, wordArray->words[i]);
    }
}

void capitalizeWords(WordArray *wordArray) {
    for (int i = 0; i < wordArray->count; i++) {
        wordArray->words[i][0] = toupper(wordArray->words[i][0]);
        for (int j = 1; j < strlen(wordArray->words[i]); j++) {
            wordArray->words[i][j] = tolower(wordArray->words[i][j]);
        }
    }
}

void concatenateWords(WordArray *wordArray, char *output) {
    output[0] = '\0';
    for (int i = 0; i < wordArray->count; i++) {
        strcat(output, wordArray->words[i]);
        if (i < wordArray->count - 1) {
            strcat(output, " ");
        }
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char output[MAX_INPUT_SIZE];
    WordArray wordArray;

    // Initialize the word array
    initializeWordArray(&wordArray);

    // Input string from user
    inputString(input, sizeof(input));

    // Split the string into words
    splitStringToWords(input, &wordArray);

    // Print the original words
    printWords(&wordArray);

    // Capitalize each word
    capitalizeWords(&wordArray);
    
    // Print the capitalized words
    printf("\nCapitalized words:\n");
    printWords(&wordArray);

    // Concatenate the words into a single string
    concatenateWords(&wordArray, output);

    // Print the concatenated string
    printf("\nConcatenated string:\n%s\n", output);

    // Free allocated memory for words
    freeWordArray(&wordArray);

    return 0;
}