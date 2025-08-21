//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

int compareWords(const void *a, const void *b)
{
    Word *wordA = (Word *)a;
    Word *wordB = (Word *)b;

    return strcmp(wordA->word, wordB->word);
}

int main()
{
    FILE *inputFile = fopen("input.txt", "r");
    char inputBuffer[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int i;

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(inputBuffer, MAX_WORD_LENGTH, inputFile)!= NULL) {
        inputBuffer[strcspn(inputBuffer, "\n")] = '\0'; // remove newline character

        for (i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, inputBuffer) == 0) {
                words[i].length++;
                break;
            }
        }

        if (i == numWords) {
            strcpy(words[numWords].word, inputBuffer);
            words[numWords].length = 1;
            numWords++;
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(Word), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s %d\n", words[i].word, words[i].length);
    }

    return 0;
}