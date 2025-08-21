//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100
#define MIN_WORD_LENGTH 3

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *wc1 = (struct word_count *)a;
    struct word_count *wc2 = (struct word_count *)b;

    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int i, j, k;
    int num_words = 0;
    struct word_count words[MAX_WORDS];

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                j = 0;
                while (j < MAX_WORD_LENGTH && isalpha(line[i])) {
                    word[j] = tolower(line[i]);
                    i++;
                    j++;
                }
                word[j] = '\0';

                if (strlen(word) >= MIN_WORD_LENGTH && strlen(word) <= MAX_WORD_LENGTH) {
                    for (k = 0; k < num_words; k++) {
                        if (strcmp(words[k].word, word) == 0) {
                            words[k].count++;
                            break;
                        }
                    }
                    if (k == num_words) {
                        strcpy(words[num_words].word, word);
                        words[num_words].count = 1;
                        num_words++;
                    }
                }
            } else {
                i++;
            }
        }
    }

    fclose(fp);

    qsort(words, num_words, sizeof(struct word_count), compare_words);

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}