//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        exit(1);
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error: Could not open file.\n");
        exit(2);
    }

    char line[1000];
    fgets(line, sizeof(line), inputFile); // Skip the first line

    fseek(inputFile, 0, SEEK_SET); // Reset the file pointer

    int numWords = 0;
    WordFrequency words[MAX_WORDS];

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            token = strtok(NULL, ",.!?;:");
            if (token!= NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    exit(3);
                }

                strcpy(words[numWords].word, token);
                words[numWords].frequency = 1;
                numWords++;
            }
        }
    }

    fclose(inputFile);

    printf("Word\t\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}