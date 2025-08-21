//Falcon-180B DATASET v1.0 Category: File handling ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *) a;
    WordCount *wordB = (WordCount *) b;
    return strcmp(wordA->word, wordB->word);
}

void printWords(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    WordCount wordCounts[MAX_FILE_SIZE];
    int numWords = 0;
    int currentLine = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, inputFile)!= NULL) {
        currentLine++;
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            strncpy(word, token, MAX_WORD_SIZE);
            word[MAX_WORD_SIZE-1] = '\0';
            if (strlen(word) > 0) {
                for (int i = 0; i < numWords; i++) {
                    if (strcmp(wordCounts[i].word, word) == 0) {
                        wordCounts[i].count++;
                        break;
                    }
                }
                if (numWords >= MAX_FILE_SIZE) {
                    printf("Error: Too many unique words in file.\n");
                    exit(1);
                }
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\r\n");
        }
    }

    fclose(inputFile);

    if (numWords == 0) {
        printf("No words found in file.\n");
    } else {
        printWords(wordCounts, numWords);
    }

    return 0;
}