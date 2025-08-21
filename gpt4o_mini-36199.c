//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100
#define LINE_LENGTH 256
#define DELIMITER ','

void readData(const char *filename, char data[MAX_LINES][LINE_LENGTH], int *lineCount) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    *lineCount = 0;
    while (fgets(data[*lineCount], LINE_LENGTH, file) && *lineCount < MAX_LINES) {
        strtok(data[*lineCount], "\n");  // Removing newline
        (*lineCount)++;
    }
    fclose(file);
}

void tokenizeLine(char *line, char *tokens[], int *tokenCount) {
    char *token = strtok(line, (const char[]){DELIMITER, '\0'});
    *tokenCount = 0;

    while (token != NULL) {
        tokens[*tokenCount] = token;
        (*tokenCount)++;
        token = strtok(NULL, (const char[]){DELIMITER, '\0'});
    }
}

void printData(char data[MAX_LINES][LINE_LENGTH], int lineCount) {
    printf("\nData Loaded:\n");
    for (int i = 0; i < lineCount; i++) {
        printf("%d: %s\n", i + 1, data[i]);
    }
}

void analyzeData(char data[MAX_LINES][LINE_LENGTH], int lineCount) {
    printf("\nData Analysis:\n");
    int frequency[256] = {0};  // Assuming ASCII characters
    
    for (int i = 0; i < lineCount; i++) {
        for (int j = 0; data[i][j] != '\0'; j++) {
            frequency[(unsigned char)data[i][j]]++;
        }
    }

    for (int i = 0; i < 256; i++) {
        if (frequency[i] > 0) {
            printf("Character '%c' appeared %d times\n", i, frequency[i]);
        }
    }
}

void mineData(char data[MAX_LINES][LINE_LENGTH], int lineCount) {
    printf("\nMining Data:\n");
    for (int i = 0; i < lineCount; i++) {
        char *tokens[10];
        int tokenCount = 0;
        tokenizeLine(data[i], tokens, &tokenCount);
        
        printf("Line %d tokens: ", i + 1);
        for (int j = 0; j < tokenCount; j++) {
            printf("[%s]", tokens[j]);
        }
        printf("\n");
    }
}

int main() {
    char data[MAX_LINES][LINE_LENGTH];
    int lineCount = 0;

    const char *filename = "data.csv";
    readData(filename, data, &lineCount);

    printData(data, lineCount);
    analyzeData(data, lineCount);
    mineData(data, lineCount);

    return 0;
}