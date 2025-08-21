//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

void read_file(FILE *fp, word_t words[]) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > 0 && len <= MAX_WORD_LENGTH) {
                word_t *w = NULL;
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (words[i].word[0] == 0) {
                        w = &words[i];
                        break;
                    }
                }
                if (w == NULL) {
                    fprintf(stderr, "Too many unique words\n");
                    exit(1);
                }
                strcpy(w->word, token);
                w->count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void sort_words(word_t words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        for (int j = i + 1; j < MAX_WORDS; j++) {
            if (words[j].count > words[i].count) {
                word_t temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }
}

void print_words(word_t words[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= 0) {
            printf("%s %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Cannot open file %s\n", argv[1]);
        exit(1);
    }

    word_t words[MAX_WORDS];
    read_file(fp, words);
    fclose(fp);

    sort_words(words);
    print_words(words);

    return 0;
}