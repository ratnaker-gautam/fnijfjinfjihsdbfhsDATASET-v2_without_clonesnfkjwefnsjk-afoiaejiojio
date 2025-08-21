//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1024

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    char *token;
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORD_COUNT) {
                fprintf(stderr, "Maximum word count exceeded\n");
                return 1;
            }
            if (strlen(token) > MAX_WORD_LENGTH) {
                fprintf(stderr, "Word length exceeds maximum limit\n");
                return 1;
            }
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                words[numWords].word = strdup(token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}