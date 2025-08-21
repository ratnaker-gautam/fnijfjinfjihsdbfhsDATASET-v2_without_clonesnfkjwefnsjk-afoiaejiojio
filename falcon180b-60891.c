//Falcon-180B DATASET v1.0 Category: Data mining ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_word_counts(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;
    return wc2->count - wc1->count;
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int word_length;
    int num_words = 0;
    WordCount word_counts[MAX_WORDS];

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            word_length = strlen(token);
            if (word_length >= MIN_WORD_LENGTH && word_length <= MAX_WORD_LENGTH) {
                strcpy(word_counts[num_words].word, token);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(file);

    qsort(word_counts, num_words, sizeof(WordCount), compare_word_counts);

    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        if (i == 9) {
            break;
        }
    }

    return 0;
}