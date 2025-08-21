//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_WORD_COUNT 10000

struct WordFrequency {
    char word[MAX_WORD_SIZE];
    int count;
};

int main() {
    FILE *fp;
    char line[MAX_WORD_SIZE];
    char word[MAX_WORD_SIZE];
    int i = 0;
    struct WordFrequency word_freq[MAX_WORD_COUNT];

    fp = fopen("input.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_SIZE, fp)) {
        char *p = strtok(line, ",.?!;:");
        while (p!= NULL) {
            strcpy(word, p);
            for (int j = 0; j < strlen(word); j++) {
                if (isalpha(word[j])) {
                    word[j] = tolower(word[j]);
                }
            }
            for (int k = 0; k < i; k++) {
                if (strcmp(word, word_freq[k].word) == 0) {
                    word_freq[k].count++;
                    break;
                }
            }
            if (i < MAX_WORD_COUNT) {
                strcpy(word_freq[i].word, word);
                word_freq[i].count = 1;
                i++;
            }
            p = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    for (int j = 0; j < i; j++) {
        printf("%s: %d\n", word_freq[j].word, word_freq[j].count);
    }

    return 0;
}