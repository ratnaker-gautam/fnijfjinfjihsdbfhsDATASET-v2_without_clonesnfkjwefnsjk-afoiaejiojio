//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compare_word(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void print_word_frequency(WordFrequency *word_frequency, int num_words) {
    qsort(word_frequency, num_words, sizeof(WordFrequency), compare_word);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_frequency[i].word, word_frequency[i].count);
    }
}

int main() {
    FILE *fp;
    char ch;
    int word_count = 0;
    char word[MAX_WORD_LENGTH];
    WordFrequency word_frequency[MAX_WORDS];

    fp = fopen("example.txt", "r");

    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            word[word_count] = tolower(ch);
            word_count++;
        } else if (word_count > 0) {
            word[word_count] = '\0';
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word_frequency[i].word, word) == 0) {
                    word_frequency[i].count++;
                    break;
                }
            }
        }
        word_count = 0;
    }

    fclose(fp);

    int num_words = 0;

    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_frequency[i].word, "")!= 0) {
            num_words++;
        }
    }

    printf("Word frequency:\n");
    print_word_frequency(word_frequency, num_words);

    return 0;
}