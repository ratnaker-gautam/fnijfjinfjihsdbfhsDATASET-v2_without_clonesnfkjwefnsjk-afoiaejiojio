//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 1000

struct word_count {
    char word[MAX_WORD_LEN];
    int count;
};

int compare(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    int word_count = 0;
    struct word_count wc[MAX_WORDS];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        char *word_start = line;
        char *word_end;

        while ((word_end = strpbrk(word_start, ",.?!;:\"'"))!= NULL) {
            *word_end = '\0';
            strcpy(word, word_start);
            word_start = word_end + 1;

            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            for (int i = 0; i < word_count; i++) {
                if (strcmp(wc[i].word, word) == 0) {
                    wc[i].count++;
                    break;
                }
            }

            if (word_count == MAX_WORDS) {
                printf("Error: maximum number of unique words exceeded.\n");
                exit(1);
            }

            strcpy(wc[word_count].word, word);
            wc[word_count].count = 1;
            word_count++;
        }
    }

    fclose(fp);

    qsort(wc, word_count, sizeof(struct word_count), compare);

    printf("Word count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }

    return 0;
}