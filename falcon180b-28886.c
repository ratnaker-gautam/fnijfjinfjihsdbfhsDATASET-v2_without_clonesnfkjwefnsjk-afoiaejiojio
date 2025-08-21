//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_WORDS 1000000
#define MAX_CHARS 10000

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *fp;
    char ch, line[MAX_CHARS];
    Word words[MAX_WORDS];
    int i, j, word_count = 0;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_CHARS, fp)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalnum(line[i])) {
                line[i] = tolower(line[i]);
            } else {
                line[i] = '\0';
            }
        }

        for (j = 0; j < strlen(line); j++) {
            if (line[j]!= '\0') {
                if (word_count >= MAX_WORDS) {
                    printf("Maximum number of words exceeded.\n");
                    exit(1);
                }

                strncpy(words[word_count].word, &line[j], MAX_WORD_LEN);
                words[word_count].count = 1;
                word_count++;
            }
        }
    }

    fclose(fp);

    qsort(words, word_count, sizeof(Word), compare);

    for (i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}