//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100

typedef struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void convertToLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int isDelimiter(char c) {
    return isspace(c) || ispunct(c);
}

void processLine(char *line, WordCount *wordCounts, int *wordCountIndex) {
    char *token = strtok(line, " \n");
    
    while (token) {
        convertToLowercase(token);
        int found = 0;
        
        for (int i = 0; i < *wordCountIndex; i++) {
            if (strcmp(wordCounts[i].word, token) == 0) {
                wordCounts[i].count++;
                found = 1;
                break;
            }
        }
        
        if (!found && *wordCountIndex < 1000) {
            strcpy(wordCounts[*wordCountIndex].word, token);
            wordCounts[*wordCountIndex].count = 1;
            (*wordCountIndex)++;
        }
        
        token = strtok(NULL, " \n");
    }
}

void printWordCounts(WordCount *wordCounts, int wordCountIndex) {
    printf("\nWord Count:\n");
    for (int i = 0; i < wordCountIndex; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

void sortWordCounts(WordCount *wordCounts, int wordCountIndex) {
    for (int i = 0; i < wordCountIndex - 1; i++) {
        for (int j = 0; j < wordCountIndex - i - 1; j++) {
            if (wordCounts[j].count < wordCounts[j + 1].count) {
                WordCount temp = wordCounts[j];
                wordCounts[j] = wordCounts[j + 1];
                wordCounts[j + 1] = temp;
            }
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
    
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[1000];
    int wordCountIndex = 0;
    
    while (fgets(line, sizeof(line), file)) {
        processLine(line, wordCounts, &wordCountIndex);
    }
    
    fclose(file);
    
    sortWordCounts(wordCounts, wordCountIndex);
    printWordCounts(wordCounts, wordCountIndex);
    
    return EXIT_SUCCESS;
}