//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 100
#define MAX_WORD_LENGTH 20
#define NUM_SENTENCES 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count_t;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;
    word_count_t word_count[MAX_NUM_WORDS];
    int i, j;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        num_words = 0;
        for (i = 0; i < strlen(line); i++) {
            if (isspace(line[i])) {
                word[num_words] = '\0';
                strcpy(word_count[num_words].word, word);
                num_words++;
                word[0] = '\0';
            } else {
                strncat(word, &line[i], 1);
            }
        }
        word[num_words] = '\0';
        strcpy(word_count[num_words].word, word);
        num_words++;
    }

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_count[i].word, word_count[i].count);
    }

    fclose(fp);
    return 0;
}