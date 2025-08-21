//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

void readWords(WordCount *words, FILE *file) {
    char word[MAX_WORD_LENGTH];
    char c;
    int i = 0;

    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            word[i] = tolower(c);
            i++;
        } else {
            if (i > 0) {
                word[i] = '\0';
                i = 0;
            }
        }
    }

    if (i > 0) {
        word[i] = '\0';
        i = 0;
    }

    words[i].count = 1;
    words[i].word[0] = '\0';
}

void countWords(WordCount *words, int numWords) {
    qsort(words, numWords, sizeof(WordCount), compare);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    int numWords = 0;

    readWords(words, file);
    countWords(words, numWords);

    fclose(file);

    return 0;
}