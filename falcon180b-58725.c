//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} Token;

void parseResume(char *resumeText) {
    Token tokens[MAX_TOKENS];
    int numTokens = 0;
    char line[MAX_LINE_LENGTH];
    char *token;

    // Split resume into lines
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        // Split each line into tokens
        token = strtok(line, " \t\n\r");
        while (token!= NULL) {
            if (numTokens >= MAX_TOKENS) {
                printf("Error: Too many tokens\n");
                exit(1);
            }
            tokens[numTokens++] = (Token) {.name = token,.value = NULL };
            token = strtok(NULL, " \t\n\r");
        }
    }

    // Print tokens
    for (int i = 0; i < numTokens; i++) {
        printf("%s: %s\n", tokens[i].name, tokens[i].value);
    }
}

int main() {
    char resumeText[MAX_LINE_LENGTH];

    // Read resume from file
    FILE *file = fopen("resume.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file\n");
        exit(1);
    }
    while (fgets(resumeText, MAX_LINE_LENGTH, file)!= NULL) {
        resumeText[strcspn(resumeText, "\n")] = '\0'; // Remove newline character
    }
    fclose(file);

    // Parse resume
    parseResume(resumeText);

    return 0;
}