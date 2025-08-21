//Falcon-180B DATASET v1.0 Category: File handling ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_LINE_LENGTH];
    int count;
} WordCount;

void readWords(FILE *file, char *line, int lineNumber, WordCount *wordCounts) {
    char *token;
    int i = 0;

    token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        if (i >= MAX_WORDS) {
            printf("Error: too many words on line %d\n", lineNumber);
            exit(1);
        }
        strcpy(wordCounts[i].word, token);
        wordCounts[i].count++;
        i++;
        token = strtok(NULL, ",.?!;:");
    }
}

void printWords(WordCount *wordCounts, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        readWords(file, line, numWords + 1, wordCounts);
        numWords++;
    }

    fclose(file);
    printWords(wordCounts, numWords);

    return 0;
}