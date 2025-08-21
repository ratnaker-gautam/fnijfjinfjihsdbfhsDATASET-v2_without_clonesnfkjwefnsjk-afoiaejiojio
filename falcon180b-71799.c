//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

typedef struct {
    char* word;
    int count;
} WordCount;

bool compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void printWords(WordCount* words, int numWords) {
    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1024];
    WordCount words[1024];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char* wordStart = line;
        while (*wordStart!= '\0' && isspace(*wordStart)) {
            wordStart++;
        }

        char* wordEnd = wordStart;
        while (*wordEnd!= '\0' &&!isspace(*wordEnd)) {
            wordEnd++;
        }

        if (wordEnd - wordStart > 0) {
            if (numWords >= sizeof(words) / sizeof(WordCount)) {
                printf("Too many words in file.\n");
                fclose(file);
                return 1;
            }

            words[numWords].word = strndup(wordStart, wordEnd - wordStart);
            words[numWords].count = 1;
            numWords++;
        }
    }

    fclose(file);
    printWords(words, numWords);

    for (int i = 0; i < numWords; i++) {
        free(words[i].word);
    }

    return 0;
}