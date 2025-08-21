//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE* inputFile;
    char inputBuffer[MAX_SENTENCE_LENGTH];
    char* token;
    WordCount wordCounts[100];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        token = strtok(inputBuffer, " ");
        while (token!= NULL) {
            if (numWords >= 100) {
                printf("Error: Too many words.\n");
                fclose(inputFile);
                return 1;
            }
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 0;
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        token = strtok(inputBuffer, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                printf("Error: Word not found.\n");
                fclose(inputFile);
                return 1;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(inputFile);

    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}