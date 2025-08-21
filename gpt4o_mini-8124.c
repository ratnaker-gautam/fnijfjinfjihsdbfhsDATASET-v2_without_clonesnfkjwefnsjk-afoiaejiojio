//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

void processText(FILE *file, int *lineCount, int *wordCount, int *charCount) {
    char line[MAX_LINE_LENGTH];
    *lineCount = 0;
    *wordCount = 0;
    *charCount = 0;

    while (fgets(line, sizeof(line), file)) {
        (*lineCount)++;
        (*charCount) += strlen(line);

        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            (*wordCount)++;
            token = strtok(NULL, " \t\n");
        }
    }
}

void displayStatistics(int lineCount, int wordCount, int charCount) {
    printf("Statistics:\n");
    printf("Number of lines: %d\n", lineCount);
    printf("Number of words: %d\n", wordCount);
    printf("Number of characters: %d\n", charCount);
}

char *toLowerCase(char *str) {
    char *lowercaseStr = malloc(strlen(str) + 1);
    if (!lowercaseStr) {
        fprintf(stderr, "Memory allocation failed.\n");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; str[i]; i++) {
        lowercaseStr[i] = tolower((unsigned char)str[i]);
    }
    lowercaseStr[strlen(str)] = '\0';  // Null-terminate the new string
    return lowercaseStr;
}

void countCharacterFrequency(FILE *file) {
    int freq[256] = {0};  // ASCII character set size

    rewind(file);  // Go back to the beginning of the file
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (isprint(ch)) {  // Only count printable characters
            freq[ch]++;
        }
    }

    printf("\nCharacter Frequencies:\n");
    for (int i = 32; i < 127; i++) {  // Print only printable ASCII characters
        if (freq[i] > 0) {
            printf("%c: %d\n", (char)i, freq[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    int lineCount, wordCount, charCount;
    processText(file, &lineCount, &wordCount, &charCount);
    displayStatistics(lineCount, wordCount, charCount);
    countCharacterFrequency(file);

    fclose(file);
    return EXIT_SUCCESS;
}