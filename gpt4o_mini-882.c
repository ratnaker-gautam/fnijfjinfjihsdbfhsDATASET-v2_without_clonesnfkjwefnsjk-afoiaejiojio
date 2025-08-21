//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORD_LENGTH 20
#define MAX_WORDS 100

void processLine(char *line, char words[MAX_WORDS][MAX_WORD_LENGTH], int *wordCount) {
    char *token = strtok(line, " \n");
    while (token != NULL) {
        strcpy(words[*wordCount], token);
        (*wordCount)++;
        token = strtok(NULL, " \n");
    }
}

void countWordOccurrences(char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount) {
    int counts[MAX_WORDS] = {0};
    
    for (int i = 0; i < wordCount; i++) {
        counts[i] = 1; // Count the first occurrence
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                counts[i]++;
                // Mark the counted word so it won't be counted again
                counts[j] = -1;
            }
        }
    }
    
    printf("\nWord Occurrences:\n");
    for (int i = 0; i < wordCount; i++) {
        if (counts[i] > 0) {
            printf("%s: %d\n", words[i], counts[i]);
        }
    }
}

void sortWords(char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount) {
    for (int i = 0; i < wordCount - 1; i++) {
        for (int j = i + 1; j < wordCount; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char temp[MAX_WORD_LENGTH];
                strcpy(temp, words[i]);
                strcpy(words[i], words[j]);
                strcpy(words[j], temp);
            }
        }
    }
}

void saveToFile(char words[MAX_WORDS][MAX_WORD_LENGTH], int wordCount) {
    FILE *file = fopen("wordlist.txt", "w");
    if (file == NULL) {
        fprintf(stderr, "Error opening file for writing.\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < wordCount; i++) {
        fprintf(file, "%s\n", words[i]);
    }
    fclose(file);
    printf("\nWord list saved to 'wordlist.txt'.\n");
}

int main() {
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open input.txt for reading.\n");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int wordCount = 0;

    printf("Reading from 'input.txt'...\n");
    while (fgets(line, sizeof(line), file)) {
        processLine(line, words, &wordCount);
    }
    fclose(file);

    printf("\nTotal words read: %d\n", wordCount);
    countWordOccurrences(words, wordCount);
    sortWords(words, wordCount);
    saveToFile(words, wordCount);

    return 0;
}