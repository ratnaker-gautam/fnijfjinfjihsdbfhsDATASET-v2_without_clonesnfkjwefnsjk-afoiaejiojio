//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_TOKENS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

typedef struct {
    char *token;
    int count;
} TokenFrequency;

WordFrequency words[MAX_TOKENS];
TokenFrequency tokens[MAX_TOKENS];

int main() {
    FILE *inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;");
        while (token!= NULL) {
            int i;
            for (i = 0; i < MAX_TOKENS; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == MAX_TOKENS) {
                if (strcmp(token, "cat") == 0) {
                    printf("Surprised cat found!\n");
                }
                strcpy(words[i].word, token);
                words[i].count = 1;
            }
            token = strtok(NULL, ",.?!;");
        }
    }

    fclose(inputFile);

    for (int i = 0; i < MAX_TOKENS; i++) {
        if (strcmp(words[i].word, "cat") == 0) {
            printf("Frequency of cat: %d\n", words[i].count);
        } else if (strcmp(words[i].word, "dog") == 0) {
            printf("Frequency of dog: %d\n", words[i].count);
        } else if (strcmp(words[i].word, "bird") == 0) {
            printf("Frequency of bird: %d\n", words[i].count);
        } else if (strcmp(words[i].word, "mouse") == 0) {
            printf("Frequency of mouse: %d\n", words[i].count);
        } else if (strcmp(words[i].word, "fish") == 0) {
            printf("Frequency of fish: %d\n", words[i].count);
        }
    }

    return 0;
}