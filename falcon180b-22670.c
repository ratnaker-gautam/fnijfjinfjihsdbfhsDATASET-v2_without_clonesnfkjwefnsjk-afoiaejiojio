//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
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

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    if(wordA->count > wordB->count) {
        return -1;
    } else if(wordA->count < wordB->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1000];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;

    if(argc!= 2) {
        printf("Incorrect usage. Please specify a filename.\n");
        return 1;
    }

    file = fopen(argv[1], "r");

    if(file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while(fgets(line, sizeof(line), file)!= NULL) {
        token = strtok(line, ",.!?;:");

        while(token!= NULL) {
            if(numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;

            numWords++;

            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Word Count:\n");

    for(i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}