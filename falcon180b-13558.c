//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: relaxed
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    char line[1000];
    WordCount wordCounts[100] = {{0}};

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (isalpha(token[i])) {
                    break;
                }
            }
            if (i == strlen(token)) {
                continue;
            }
            int j;
            for (j = 0; j < 100; j++) {
                if (strcmp(wordCounts[j].word, token) == 0) {
                    wordCounts[j].count++;
                    break;
                }
            }
            if (j == 100) {
                strncpy(wordCounts[j].word, token, MAX_WORD_LENGTH);
                wordCounts[j].count = 1;
            }
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    for (int i = 0; i < 100; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }

    return 0;
}