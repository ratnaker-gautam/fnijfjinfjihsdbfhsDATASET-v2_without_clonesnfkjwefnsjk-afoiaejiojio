//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 128

// Function to check if a character is a valid letter
int isLetter(char c) {
    if (isalpha(c)) {
        return 1;
    } else {
        return 0;
    }
}

// Function to check if a string is a valid word
int isValidWord(char *word) {
    int i;
    for (i = 0; i < strlen(word); i++) {
        if (!isLetter(word[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to convert a string to lowercase
void toLowerCase(char *str) {
    int i;
    for (i = 0; i < strlen(str); i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to extract metadata from a line of text
void extractMetadata(char *line) {
    char *word, *word2;
    int i, j;

    // Extract keywords
    word = strtok(line, " ");
    while (word!= NULL) {
        toLowerCase(word);
        if (isValidWord(word)) {
            printf("Keyword: %s\n", word);
        }
        word = strtok(NULL, " ");
    }

    // Extract phrases
    word = strtok(line, " ");
    while (word!= NULL) {
        toLowerCase(word);
        if (isValidWord(word)) {
            word2 = strtok(NULL, " ");
            while (word2!= NULL) {
                toLowerCase(word2);
                if (isValidWord(word2)) {
                    printf("Phrase: %s %s\n", word, word2);
                }
                word2 = strtok(NULL, " ");
            }
        }
        word = strtok(NULL, " ");
    }
}

// Function to read a file and extract metadata
void extractFileMetadata(FILE *file) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        extractMetadata(line);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    if (argc!= 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }
    extractFileMetadata(file);
    fclose(file);
    return 0;
}