//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256
#define DELIMITER ','

void parseCSVLine(char *line, char tokens[][MAX_TOKEN_LENGTH], int *tokenCount) {
    char *token = strtok(line, ",");
    *tokenCount = 0;

    while (token != NULL) {
        strncpy(tokens[*tokenCount], token, MAX_TOKEN_LENGTH - 1);
        tokens[*tokenCount][MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null termination
        (*tokenCount)++;
        token = strtok(NULL, ",");
    }
}

void printCSVTokens(char tokens[][MAX_TOKEN_LENGTH], int tokenCount) {
    for (int i = 0; i < tokenCount; i++) {
        printf("Token %d: %s\n", i + 1, tokens[i]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *csvFile = fopen(argv[1], "r");
    if (csvFile == NULL) {
        perror("Failed to open the file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char tokens[10][MAX_TOKEN_LENGTH]; // Assuming a max of 10 tokens per line
    int tokenCount;

    printf("Reading from CSV file: %s\n\n", argv[1]);

    while (fgets(line, sizeof(line), csvFile)) {
        line[strcspn(line, "\n")] = 0; // Remove the new line character
        parseCSVLine(line, tokens, &tokenCount);
        printCSVTokens(tokens, tokenCount);
        printf("\n");
    }

    fclose(csvFile);
    return 0;
}