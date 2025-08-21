//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    struct word_count *word_counts = NULL;
    int num_words = 0;

    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        num_words = 0;
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            if (strlen(token) > 0) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of words exceeded\n");
                    exit(1);
                }
                strcpy(word_counts[num_words].word, token);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);

    printf("Word\t\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}