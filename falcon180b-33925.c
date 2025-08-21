//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define LOG_FILE "log.txt"
#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void read_log_file(FILE *fp, WordCount *word_counts) {
    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len >= MAX_WORD_SIZE) {
                len = MAX_WORD_SIZE - 1;
            }
            strncpy(word_counts[0].word, token, len);
            word_counts[0].word[len] = '\0';
            word_counts[0].count++;
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void sort_word_counts(WordCount *word_counts, int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (word_counts[j].count > word_counts[i].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }
}

void print_word_counts(WordCount *word_counts, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *fp = fopen(LOG_FILE, "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    WordCount word_counts[100];
    int count = 0;

    read_log_file(fp, word_counts);

    sort_word_counts(word_counts, count);

    print_word_counts(word_counts, count);

    fclose(fp);

    return 0;
}