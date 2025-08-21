//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void* a, const void* b) {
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
    FILE* file;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i = 0;
    int j = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int len = strlen(line);
        char* token = strtok(line, " \t\n\r\f\v,.?!;:\"'");

        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Reached maximum number of words.\n");
                exit(1);
            }

            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: Word is too long.\n");
                exit(1);
            }

            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;

            if (numWords >= MAX_WORDS) {
                break;
            }

            token = strtok(NULL, " \t\n\r\f\v,.?!;:\"'");
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordCount), compare);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}