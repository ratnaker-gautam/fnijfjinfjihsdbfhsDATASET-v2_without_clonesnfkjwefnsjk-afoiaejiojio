//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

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
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int word_count = 0;
    WordFrequency frequency[MAX_WORDS];

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(frequency[i].word, word) == 0) {
                    frequency[i].count++;
                    break;
                }
            }
            if (i == word_count) {
                strcpy(frequency[word_count].word, word);
                frequency[word_count].count = 1;
                word_count++;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s\t%d\n", frequency[i].word, frequency[i].count);
    }

    return 0;
}