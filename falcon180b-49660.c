//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_TOKENS 100
#define MAX_TOKEN_LENGTH 100

typedef struct {
    char *name;
    char *value;
} MetadataToken;

int numTokens = 0;
MetadataToken tokens[MAX_TOKENS];

void addToken(char *name, char *value) {
    if (numTokens >= MAX_TOKENS) {
        printf("Error: Maximum number of tokens reached.\n");
        exit(1);
    }
    tokens[numTokens].name = strdup(name);
    tokens[numTokens].value = strdup(value);
    numTokens++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_TOKEN_LENGTH];
    while (fgets(line, MAX_TOKEN_LENGTH, file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            char *name = strtok(token, ":=");
            char *value = strtok(NULL, ":=");
            if (name!= NULL && value!= NULL) {
                addToken(name, value);
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    printf("Number of tokens: %d\n", numTokens);
    for (int i = 0; i < numTokens; i++) {
        printf("Token %d:\n", i);
        printf("  Name: %s\n", tokens[i].name);
        printf("  Value: %s\n\n", tokens[i].value);
    }

    return 0;
}