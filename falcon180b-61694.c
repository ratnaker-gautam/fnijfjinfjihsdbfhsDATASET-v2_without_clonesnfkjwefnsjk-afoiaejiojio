//Falcon-180B DATASET v1.0 Category: Data mining ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <stdbool.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 30

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

WordFrequency words[MAX_WORDS];
int numWords = 0;

void tokenize(char *line) {
    char *token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        int length = strlen(token);
        if (length <= MAX_WORD_LENGTH) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, token);
                words[numWords].frequency = 1;
                numWords++;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void printWords() {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    time_t startTime, endTime;
    double elapsedTime;

    srand(time(NULL));
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    time(&startTime);
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        tokenize(line);
    }
    time(&endTime);
    elapsedTime = difftime(endTime, startTime);

    fclose(file);
    printf("Number of words: %d\n", numWords);
    printf("Elapsed time: %.2f seconds\n", elapsedTime);
    printWords();

    return 0;
}