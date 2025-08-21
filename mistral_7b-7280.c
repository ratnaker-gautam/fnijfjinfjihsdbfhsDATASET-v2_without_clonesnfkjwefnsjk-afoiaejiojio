//MISTRAL-7B DATASET v1.0 Category: Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_WORDS 100
#define WORD_LENGTH_MAX 50

typedef struct Word {
    char word[WORD_LENGTH_MAX];
    int count;
} Word;

bool is_delimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n');
}

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_words = 0;
    Word words[MAX_NUM_WORDS];

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Unable to open file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)) {
        token = strtok(line, " \t\n");
        while (token != NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Too many words\n");
                exit(1);
            }

            strcpy(words[num_words].word, token);
            words[num_words].count++;

            token = strtok(NULL, " \t\n");
            num_words++;
        }
    }

    fclose(fp);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}