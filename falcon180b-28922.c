//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define WORD_MAX 1000000
#define CHAR_MAX 100

typedef struct {
    char word[CHAR_MAX];
    int count;
} WordFrequency;

int compare(const void *a, const void *b) {
    WordFrequency *w1 = (WordFrequency *)a;
    WordFrequency *w2 = (WordFrequency *)b;
    if (w1->count > w2->count)
        return -1;
    else if (w1->count < w2->count)
        return 1;
    else
        return 0;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[WORD_MAX];
    char word[CHAR_MAX];
    WordFrequency word_frequency[WORD_MAX];
    int i, j, k, l;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Cannot open file %s\n", argv[1]);
        exit(1);
    }

    memset(word_frequency, 0, sizeof(word_frequency));

    while (fgets(line, WORD_MAX, fp)!= NULL) {
        l = strlen(line);
        for (i = 0; i < l; i++) {
            if (isalpha(line[i])) {
                j = 0;
                while (isalpha(line[i + j])) {
                    word[j] = tolower(line[i + j]);
                    j++;
                }
                word[j] = '\0';
                for (k = 0; k < WORD_MAX; k++) {
                    if (strcmp(word_frequency[k].word, word) == 0) {
                        word_frequency[k].count++;
                        break;
                    }
                }
                if (k == WORD_MAX) {
                    strcpy(word_frequency[k].word, word);
                    word_frequency[k].count = 1;
                }
            }
        }
    }

    qsort(word_frequency, WORD_MAX, sizeof(word_frequency[0]), compare);

    for (i = 0; i < WORD_MAX; i++) {
        printf("%s %d\n", word_frequency[i].word, word_frequency[i].count);
    }

    fclose(fp);
    return 0;
}