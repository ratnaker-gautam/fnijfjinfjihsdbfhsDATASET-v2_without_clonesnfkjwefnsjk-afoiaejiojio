//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_SIZE 100
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordFrequency;

bool is_alpha(char c) {
    return isalpha(tolower(c));
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    int num_words = 0;
    WordFrequency word_freq[MAX_WORD_COUNT] = {0};
    char word[MAX_WORD_SIZE] = {0};
    char *token;

    while ((token = strtok(NULL, ",.?!;:\"'"))!= NULL) {
        if (num_words >= MAX_WORD_COUNT) {
            printf("Maximum number of words exceeded\n");
            break;
        }

        if (strlen(token) >= MAX_WORD_SIZE) {
            printf("Word too long: %s\n", token);
            continue;
        }

        strcpy(word, token);
        num_words++;

        WordFrequency *freq = word_freq;
        while (freq->count > 0) {
            if (strcmp(freq->word, word) == 0) {
                freq->count++;
                break;
            }
            freq++;
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_freq[i].word, word_freq[i].count);
    }

    return 0;
}