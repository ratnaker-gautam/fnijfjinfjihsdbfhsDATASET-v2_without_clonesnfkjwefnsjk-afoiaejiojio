//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_SENTENCE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;

    if (wordA->count > wordB->count) {
        return -1;
    } else if (wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE* inputFile;
    char sentence[MAX_SENTENCE_LENGTH];
    WordCount words[1000];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    while (fgets(sentence, MAX_SENTENCE_LENGTH, inputFile)!= NULL) {
        char* token = strtok(sentence, ",.?!;:");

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
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }

                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word count:\n");

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}