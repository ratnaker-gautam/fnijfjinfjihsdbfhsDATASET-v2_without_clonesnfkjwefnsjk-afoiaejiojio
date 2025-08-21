//Falcon-180B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[MAX_LINE_LENGTH];
    WordCount words[1000];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char *token = strtok(line, ",.?!;");
        while (token!= NULL) {
            int j;
            for (j = 0; j < numWords; j++) {
                if (strcmp(token, words[j].word) == 0) {
                    words[j].count++;
                    break;
                }
            }
            if (j == numWords) {
                if (numWords >= 1000) {
                    printf("Error: Too many unique words.\n");
                    return 1;
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.?!;");
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}