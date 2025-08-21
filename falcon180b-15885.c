//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

void InitializeWordFrequency(WordFrequency *word_frequency) {
    memset(word_frequency, 0, sizeof(WordFrequency));
}

int CompareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *input_file;
    char line[1024];
    WordFrequency word_frequency[MAX_WORDS];
    int num_words = 0;

    InitializeWordFrequency(word_frequency);

    input_file = fopen("input.txt", "r");

    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_frequency[i].word, token) == 0) {
                    word_frequency[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    exit(1);
                }

                strcpy(word_frequency[num_words].word, token);
                word_frequency[num_words].count = 1;
                num_words++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    qsort(word_frequency, num_words, sizeof(WordFrequency), CompareWords);

    printf("Word\tFrequency\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_frequency[i].word, word_frequency[i].count);
    }

    return 0;
}