//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORD_LENGTH 50
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 100

struct Word {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

void read_file(FILE *fp, struct Word words[MAX_NUM_WORDS]) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int num_words = 0;
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        token = strtok(line, " \t\n\r\f\v,.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_NUM_WORDS) {
                printf("Error: Too many words!\n");
                exit(1);
            }
            strcpy(words[num_words].word, token);
            words[num_words].frequency = 1;
            num_words++;
            token = strtok(NULL, " \t\n\r\f\v,.?!;:");
        }
    }
}

void count_words(struct Word words[MAX_NUM_WORDS]) {
    int i, j;
    for (i = 0; i < MAX_NUM_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_NUM_WORDS; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].frequency += words[j].frequency;
                words[j].frequency = 0;
            }
        }
    }
}

void print_words(struct Word words[MAX_NUM_WORDS]) {
    int i;
    for (i = 0; i < MAX_NUM_WORDS; i++) {
        if (words[i].frequency > 0) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file!\n");
        exit(1);
    }
    struct Word words[MAX_NUM_WORDS];
    read_file(fp, words);
    fclose(fp);
    count_words(words);
    print_words(words);
    return 0;
}