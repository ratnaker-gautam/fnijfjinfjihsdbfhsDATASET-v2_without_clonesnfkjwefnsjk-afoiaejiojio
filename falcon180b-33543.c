//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORD_LEN 50
#define MAX_WORDS 1000

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int freq;
} WordFreq;

int main() {
    FILE* fp;
    char line[1024];
    char word[MAX_WORD_LEN + 1];
    int i, j, k, word_count = 0;
    WordFreq words[MAX_WORDS];

    memset(words, 0, sizeof(words));

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                j = 0;
                while (j < MAX_WORD_LEN && isalpha(line[i + j])) {
                    word[j++] = tolower(line[i + j]);
                }
                word[j] = '\0';
                for (k = 0; k < word_count; k++) {
                    if (strcmp(words[k].word, word) == 0) {
                        words[k].freq++;
                        break;
                    }
                }
                if (k == word_count) {
                    if (word_count >= MAX_WORDS) {
                        printf("Maximum number of words reached.\n");
                        break;
                    }
                    strcpy(words[word_count].word, word);
                    words[word_count].freq = 1;
                    word_count++;
                }
            }
            i++;
        }
    }

    fclose(fp);

    printf("Word\tFrequency\n");
    for (i = 0; i < word_count; i++) {
        printf("%s\t%d\n", words[i].word, words[i].freq);
    }

    return 0;
}