//Falcon-180B DATASET v1.0 Category: Text processing ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        exit(1);
    }
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordCount words[MAX_WORDS] = { 0 };
    int numWords = 0;
    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isspace(*p)) {
                *p = '\0';
                if (strlen(word) > 0) {
                    int i;
                    for (i = 0; i < numWords; i++) {
                        if (strcmp(words[i].word, word) == 0) {
                            words[i].count++;
                            break;
                        }
                    }
                    if (i == numWords) {
                        if (numWords >= MAX_WORDS) {
                            fprintf(stderr, "Too many unique words\n");
                            exit(1);
                        }
                        strcpy(words[numWords].word, word);
                        words[numWords].count = 1;
                        numWords++;
                    }
                }
                p++;
                strcpy(word, "");
            } else {
                strncat(word, p, 1);
                p++;
            }
        }
    }
    qsort(words, numWords, sizeof(WordCount), compareWords);
    printf("Total words: %d\n", numWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
    return 0;
}