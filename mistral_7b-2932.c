//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEYWORD_COUNT 5
char* keywords[KEYWORD_COUNT] = { "apple", "banana", "orange", "pear", "grape" };

int main(int argc, char** argv) {
    FILE* inputFile = NULL;
    FILE* outputFile = NULL;
    char buffer[1024] = { 0 };
    char* token = NULL;
    int keywordsFound = 0;

    if (argc != 3) {
        printf("Usage: %s <input.txt> <output.txt>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file.");
        return 1;
    }

    outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Error opening output file.");
        fclose(inputFile);
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), inputFile)) {
        token = strtok(buffer, " \t\n\r.,;:!?");
        while (token != NULL) {
            int lowerCase = 1;
            int i;

            for (i = 0; i < KEYWORD_COUNT; i++) {
                int len = strlen(keywords[i]);
                if (strlen(token) >= len) {
                    int match = 1;
                    int j;

                    for (j = 0; j < len; j++) {
                        if (tolower(token[j]) != tolower(keywords[i][j])) {
                            match = 0;
                            break;
                        }
                    }

                    if (match) {
                        keywordsFound++;
                        fprintf(outputFile, "%s", buffer);
                        break;
                    }
                }
            }

            token = strtok(NULL, " \t\n\r.,;:!?");
        }
    }

    fclose(inputFile);
    fclose(outputFile);

    printf("Keywords found: %d\n", keywordsFound);
    return 0;
}