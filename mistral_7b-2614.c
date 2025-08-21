//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_LINE 1024
#define WORD_SIZE 50

void readFile(const char *filename) {
    FILE *file = NULL;
    char line[MAX_LINE] = {0};
    int lineNumber = 1;

    file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    printf("\n\nWelcome, adventurer! Prepare to unravel the mystic secrets hidden within the text file.\n");
    printf("File: %s\n", filename);

    while (fgets(line, MAX_LINE, file) != NULL) {
        lineNumber++;

        printf("\nLine %d: %s", lineNumber, line);

        // Inquisitive messages based on line content
        if (strstr(line, "mystic") || strstr(line, "magic")) {
            printf("\nAha! This line contains the word 'mystic' or 'magic'.\n");
        }

        if (strstr(line, "secret")) {
            printf("\nThis line may hold a secret! Keep it a secret, adventurer.\n");
        }

        if (strlen(line) > WORD_SIZE) {
            printf("\nThis line is long and intriguing! Let's see what it holds.\n");
            char *token = strtok(line, " ");
            int wordCount = 0;

            while (token != NULL) {
                printf("\nWord %d: %s", ++wordCount, token);
                token = strtok(NULL, " ");
            }
        }

        if (strchr(line, '!') != NULL) {
            printf("\nThis line contains an exclamation mark! Perhaps it's a warning or a call to action.\n");
        }

        if (strchr(line, '?') != NULL) {
            printf("\nThis line contains a question mark! Answering this question might reveal more secrets.\n");
        }

        // Cleanup
        memset(line, 0, MAX_LINE);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("\nUsage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    readFile(argv[1]);
    return EXIT_SUCCESS;
}