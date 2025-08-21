//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKENS 100

typedef struct {
    char *name;
    int value;
} Token;

Token tokens[MAX_TOKENS];
int numTokens = 0;

void addToken(char *name, int value) {
    if (numTokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[numTokens++] = (Token) {.name = name,.value = value };
}

int getTokenValue(char *name) {
    for (int i = 0; i < numTokens; i++) {
        if (strcmp(tokens[i].name, name) == 0) {
            return tokens[i].value;
        }
    }
    printf("Error: Unknown token '%s'.\n", name);
    exit(1);
}

void parseResume(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", filename);
        exit(1);
    }
    char line[512];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            if (strlen(token) == 0) {
                token = strtok(NULL, " \t\n\r\f");
                continue;
            }
            addToken(token, 1);
            token = strtok(NULL, " \t\n\r\f");
        }
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <resume.txt>\n", argv[0]);
        exit(1);
    }
    parseResume(argv[1]);
    return 0;
}