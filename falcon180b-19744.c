//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char *wordStart = line;
        while ((wordStart = strtok(wordStart, " \n\t\r\f\v"))!= NULL) {
            int wordLength = strlen(wordStart);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Error: Word '%s' is too long (max %d characters)\n", wordStart, MAX_WORD_LENGTH);
                return 1;
            }

            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, wordStart) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many unique words (max %d)\n", MAX_WORDS);
                    return 1;
                }

                strcpy(words[numWords].word, wordStart);
                words[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(inputFile);

    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}