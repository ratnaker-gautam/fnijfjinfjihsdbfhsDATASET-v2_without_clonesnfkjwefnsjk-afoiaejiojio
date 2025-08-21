//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50
#define THRESHOLD 5

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    FILE *fp;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    struct word_count words[MAX_WORDS];

    fp = fopen("spam.txt", "r");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    memset(words, 0, sizeof(words));

    while (fgets(line, sizeof(line), fp)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                for (j = 0; j < strlen(word); j++) {
                    if (isalpha(line[i + j])) {
                        strncat(word, &line[i], j + 1);
                        break;
                    }
                }

                for (k = 0; k < MAX_WORDS; k++) {
                    if (strcmp(word, words[k].word) == 0) {
                        words[k].count++;
                        break;
                    }
                }

                if (k == MAX_WORDS) {
                    strcpy(words[k].word, word);
                    words[k].count = 1;
                }
            }
        }
    }

    fclose(fp);

    qsort(words, MAX_WORDS, sizeof(struct word_count), compare);

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count >= THRESHOLD) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}