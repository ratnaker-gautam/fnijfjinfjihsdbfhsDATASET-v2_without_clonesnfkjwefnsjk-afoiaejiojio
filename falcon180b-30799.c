//Falcon-180B DATASET v1.0 Category: Text processing ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputBuffer[1024];
    char *delimiters = ",.?!;:\"'()[]{}<>";
    int wordCount = 0;
    WordCount words[MAX_WORDS];

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        char *token = strtok(inputBuffer, delimiters);
        while (token!= NULL) {
            if (wordCount >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                return 1;
            }

            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word length exceeds maximum limit.\n");
                return 1;
            }

            strcpy(words[wordCount].word, token);
            words[wordCount].count = 1;

            token = strtok(NULL, delimiters);
            wordCount++;
        }
    }

    fclose(inputFile);

    printf("Word\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    return 0;
}