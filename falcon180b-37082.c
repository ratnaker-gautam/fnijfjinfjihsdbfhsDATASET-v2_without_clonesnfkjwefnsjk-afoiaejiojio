//Falcon-180B DATASET v1.0 Category: Text processing ; Style: real-life
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = a;
    const WordCount *wordB = b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'()[]{}<>");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                printf("Warning: word \"%s\" is too long and will be truncated.\n", token);
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(word, token, wordLength);
            word[wordLength] = '\0';
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Warning: maximum number of words (%d) reached.\n", MAX_WORDS);
                    break;
                }
                strncpy(wordCounts[numWords].word, word, MAX_WORD_LENGTH);
                wordCounts[numWords].word[MAX_WORD_LENGTH - 1] = '\0';
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:\"'()[]{}<>");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}