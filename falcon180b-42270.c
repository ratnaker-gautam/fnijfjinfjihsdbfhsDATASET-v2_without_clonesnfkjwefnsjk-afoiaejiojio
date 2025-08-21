//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000
#define WORD_MAX_LEN 256

typedef struct {
    char word[WORD_MAX_LEN];
    int freq;
} WordFreq;

int compare(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *file;
    char line[1024];
    char *word;
    WordFreq words[MAX_WORDS];
    int num_words = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, " \t\n\r\f");
        while (word!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Maximum number of words reached.\n");
                return 2;
            }
            int len = strlen(word);
            if (len > WORD_MAX_LEN) {
                printf("Error: Word is too long.\n");
                return 3;
            }
            strcpy(words[num_words].word, word);
            words[num_words].freq = 1;
            num_words++;
            word = strtok(NULL, " \t\n\r\f");
        }
    }

    qsort(words, num_words, sizeof(WordFreq), compare);

    printf("Word\tFrequency\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", words[i].word, words[i].freq);
    }

    return 0;
}