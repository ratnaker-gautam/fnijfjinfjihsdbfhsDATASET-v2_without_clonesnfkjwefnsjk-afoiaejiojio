//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LEN 20

struct word_freq {
    char word[MAX_WORD_LEN];
    int freq;
};

void read_words(char *filename, struct word_freq *words) {
    FILE *fp;
    char ch, word[MAX_WORD_LEN];
    int i, len;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", filename);
        exit(1);
    }

    i = 0;
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            len = 0;
            while (isalpha(ch)) {
                word[len++] = tolower(ch);
                ch = fgetc(fp);
            }
            word[len] = '\0';
            strcpy(words[i].word, word);
            words[i++].freq = 1;
        }
    }

    fclose(fp);
}

void calc_spam_score(struct word_freq *words, int n, char *text) {
    int i, j;
    double score = 0.0;

    for (i = 0; i < n; i++) {
        for (j = 0; j < strlen(text); j++) {
            if (strncmp(words[i].word, &text[j], strlen(words[i].word)) == 0) {
                score += (double)words[i].freq / strlen(text);
                break;
            }
        }
    }

    printf("Spam score: %.2f\n", score);
}

int main(int argc, char *argv[]) {
    struct word_freq words[MAX_WORDS];
    char text[10000];

    if (argc < 3) {
        printf("Usage: %s <training_file> <text_file>\n", argv[0]);
        exit(1);
    }

    read_words(argv[1], words);
    fgets(text, sizeof(text), stdin);

    calc_spam_score(words, MAX_WORDS, text);

    return 0;
}