//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 256
#define MAX_TOKENS 100

void printCSVRow(char *row) {
    char *token;
    int tokenCount = 0;

    // Start tokenizing the row, just like I tokenize my spaghetti!
    token = strtok(row, ",");
    while (token != NULL && tokenCount < MAX_TOKENS) {
        printf("Token %d: %s\n", tokenCount + 1, token);
        token = strtok(NULL, ",");
        tokenCount++;
    }
    printf("End of row detection... Next victim!\n");
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Oh no! I can't find the file! Where's my CSV?!\n");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int lineNumber = 0;

    // Reading the file line by line because I don't have a reader that reads in waves
    while (fgets(line, sizeof(line), file)) {
        printf("=====================================\n");
        printf("Line %d: %s", lineNumber + 1, line);
        printCSVRow(line);
        lineNumber++;
    }

    fclose(file);
    printf("That's all folks! Time for a CSV siesta.\n");
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Hey you! Did you forget to provide the CSV file? Come on, it's right there!\n");
        return EXIT_FAILURE;
    }

    printf("Let's dive into this CSV file: %s\n", argv[1]);
    readCSVFile(argv[1]);

    return EXIT_SUCCESS;
}