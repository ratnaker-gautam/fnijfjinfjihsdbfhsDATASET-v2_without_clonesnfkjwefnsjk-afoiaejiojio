//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    Word words[MAX_WORDS];
    int numWords = 0;
    int totalWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        totalWords += countWords(line, words, MAX_WORDS);
        numWords = 0;

        for (i = 0; i < totalWords; i++) {
            if (words[i].count > 0) {
                qsort(words, numWords, sizeof(Word), compare);
                printf("%s: %d\n", words[i].word, words[i].count);
                numWords++;
            }
        }
    }

    fclose(file);
    return 0;
}

int countWords(char *line, Word *words, int maxWords) {
    char *wordStart;
    char *wordEnd;
    int numWords = 0;

    wordStart = line;
    while ((wordEnd = strpbrk(wordStart, ",.!?;:\"'"))!= NULL) {
        if (numWords >= maxWords) {
            break;
        }

        *wordEnd = '\0';
        wordEnd++;

        while (isspace(*wordStart)) {
            wordStart++;
        }

        strcpy(words[numWords].word, wordStart);
        words[numWords].count = 1;
        numWords++;

        wordStart = wordEnd;
    }

    if (numWords < maxWords) {
        strcpy(words[numWords].word, wordStart);
        words[numWords].count = 1;
        numWords++;
    }

    return numWords;
}