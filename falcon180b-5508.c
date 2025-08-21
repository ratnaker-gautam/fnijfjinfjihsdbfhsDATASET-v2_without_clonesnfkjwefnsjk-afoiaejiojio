//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[1000];
    char word[MAX_WORD_LENGTH];
    int num_words = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            strcpy(word, token);
            num_words++;
            token = strtok(NULL, ",.!?;:");
        }
    }

    WordFrequency *word_frequencies = malloc(num_words * sizeof(WordFrequency));
    if (word_frequencies == NULL) {
        printf("Error allocating memory.\n");
        return 1;
    }

    memset(word_frequencies, 0, num_words * sizeof(WordFrequency));

    rewind(fp);

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *token = strtok(line, ",.!?;:");
        while (token!= NULL) {
            strcpy(word, token);
            int i = 0;
            while (i < num_words && strcmp(word, word_frequencies[i].word)!= 0) {
                i++;
            }
            if (i == num_words) {
                strcpy(word_frequencies[num_words - 1].word, word);
                word_frequencies[num_words - 1].count = 1;
                num_words++;
            } else {
                word_frequencies[i].count++;
            }
            token = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);

    printf("Word frequencies:\n");
    for (int i = 0; i < num_words; i++) {
        if (word_frequencies[i].count > 0) {
            printf("%s: %d\n", word_frequencies[i].word, word_frequencies[i].count);
        }
    }

    free(word_frequencies);
    return 0;
}