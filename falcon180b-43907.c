//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char *word;
    int count;
} word_count_t;

void process_line(char *line, word_count_t *word_counts) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < MAX_WORD_SIZE && word[i]!= '\0'; i++) {
            if (!isalpha(word[i])) {
                word[i] = '\0';
            }
        }
        word_count_t *wc = NULL;
        for (i = 0; i < MAX_LINE_SIZE && word_counts[i].word!= NULL; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                wc = &word_counts[i];
                break;
            }
        }
        if (wc == NULL) {
            wc = &word_counts[i];
            strncpy(wc->word, word, MAX_WORD_SIZE);
            wc->count = 1;
        } else {
            wc->count++;
        }
        word = strtok(NULL, " ");
    }
}

int main() {
    FILE *fp;
    char line[MAX_LINE_SIZE];
    word_count_t word_counts[MAX_LINE_SIZE];
    memset(word_counts, 0, sizeof(word_counts));

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    int line_count = 0;
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        process_line(line, word_counts);
        line_count++;
        if (line_count % 1000 == 0) {
            printf("\r%d lines processed...", line_count);
            fflush(stdout);
        }
    }

    fclose(fp);

    printf("\n");
    printf("Word counts:\n");
    for (int i = 0; i < MAX_LINE_SIZE && word_counts[i].word!= NULL; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}