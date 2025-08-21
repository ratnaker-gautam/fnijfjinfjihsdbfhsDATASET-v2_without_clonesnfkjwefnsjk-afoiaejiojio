//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char *word;
    int count;
} WordCount;

void init_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }
}

void add_word(char *word, WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word == NULL) {
            word_counts[i].word = strdup(word);
            word_counts[i].count = 1;
            break;
        } else if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            break;
        }
    }
}

void print_word_counts(WordCount *word_counts) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word!= NULL) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *fp;
    char line[MAX_WORD_LEN];
    char *token;
    WordCount word_counts[MAX_WORDS];

    init_word_counts(word_counts);

    fp = fopen("resume.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open resume.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            add_word(token, word_counts);
            token = strtok(NULL, " \t\n\r\f");
        }
    }

    fclose(fp);

    print_word_counts(word_counts);

    return 0;
}