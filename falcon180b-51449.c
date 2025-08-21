//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_WORDS_PER_LINE 100
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    char input_file[MAX_LINES][MAX_WORDS_PER_LINE][MAX_WORD_LENGTH];
    int num_lines = 0;
    int num_words = 0;
    int i, j, k;

    FILE *fp;
    char line[MAX_LINES][MAX_WORDS_PER_LINE][MAX_WORD_LENGTH];
    char *token;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    while (fgets(line[num_lines], MAX_WORDS_PER_LINE * MAX_WORD_LENGTH, fp)!= NULL) {
        num_lines++;
    }

    fclose(fp);

    for (i = 0; i < num_lines; i++) {
        token = strtok(line[i], " ");
        while (token!= NULL) {
            num_words++;
            strcpy(input_file[num_words - 1][i], token);
            token = strtok(NULL, " ");
        }
    }

    qsort(input_file, num_words, sizeof(char *), compareWords);

    printf("Sorted words:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\n", input_file[i]);
    }

    return 0;
}