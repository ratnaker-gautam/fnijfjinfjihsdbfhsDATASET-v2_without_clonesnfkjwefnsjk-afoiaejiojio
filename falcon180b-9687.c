//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCES 50
#define MAX_SENTENCE_LENGTH 200

// Function prototypes
void tokenize(char* sentence, char** tokens);
void parseResume(char* resume);

int main() {
    char resume[MAX_SENTENCES][MAX_SENTENCE_LENGTH];
    int numSentences = 0;

    printf("Enter your resume:\n");
    fgets(resume[numSentences], MAX_SENTENCE_LENGTH, stdin);
    numSentences++;

    while (fgets(resume[numSentences], MAX_SENTENCE_LENGTH, stdin)!= NULL) {
        numSentences++;
    }

    printf("Parsing resume...\n");
    parseResume(resume[0]);

    return 0;
}

void tokenize(char* sentence, char** tokens) {
    int numWords = 0;
    char* token = strtok(sentence, " ");

    while (token!= NULL) {
        tokens[numWords] = token;
        numWords++;
        token = strtok(NULL, " ");
    }
}

void parseResume(char* resume) {
    char* tokens[MAX_WORDS];
    int numTokens;

    tokenize(resume, tokens);

    for (int i = 0; i < numTokens; i++) {
        if (strcmp(tokens[i], "Objective") == 0) {
            printf("Objective: ");
            for (int j = i + 1; j < numTokens; j++) {
                printf("%s ", tokens[j]);
            }
            printf("\n");
        } else if (strcmp(tokens[i], "Education") == 0) {
            printf("Education:\n");
            for (int j = i + 1; j < numTokens; j++) {
                printf("%s ", tokens[j]);
            }
            printf("\n");
        } else if (strcmp(tokens[i], "Experience") == 0) {
            printf("Experience:\n");
            for (int j = i + 1; j < numTokens; j++) {
                printf("%s ", tokens[j]);
            }
            printf("\n");
        }
    }
}