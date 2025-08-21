//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define WORD_LEN 20

struct word_freq {
    char word[WORD_LEN];
    int freq;
};

int main() {
    FILE *fp;
    char line[1000];
    char word[WORD_LEN];
    struct word_freq wf[MAX_WORDS];
    int i = 0;
    int j = 0;

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("File not found\n");
        exit(0);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], WORD_LEN);
                word[WORD_LEN-1] = '\0';
                for (j = 0; j < i; j++) {
                    if (isalpha(line[j])) {
                        strncat(word, &line[j], 1);
                    }
                }
                break;
            }
        }
        if (i == strlen(line)) {
            continue;
        }
        for (j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word, wf[j].word) == 0) {
                wf[j].freq++;
                break;
            }
        }
        if (j == MAX_WORDS) {
            strcpy(wf[j].word, word);
            wf[j].freq = 1;
            j++;
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");
    for (i = 0; i < j; i++) {
        printf("%s\t%d\n", wf[i].word, wf[i].freq);
    }

    return 0;
}