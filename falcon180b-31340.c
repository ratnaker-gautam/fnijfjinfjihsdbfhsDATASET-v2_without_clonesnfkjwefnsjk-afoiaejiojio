//Falcon-180B DATASET v1.0 Category: Text processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LEN];
    char* words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v.,!?;:\"'");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words.\n");
                return 1;
            }
            words[numWords++] = word;
            word = strtok(NULL, " \t\n\r\f\v.,!?;:\"'");
        }
    }

    qsort(words, numWords, sizeof(char*), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i], 1);
    }

    return 0;
}