//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_count(WordCount *word_count) {
    strcpy(word_count->word, "");
    word_count->count = 0;
}

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void count_words(char *line, WordCount *word_counts, int num_word_counts) {
    char *word = strtok(line, ",.?!;:");
    while (word!= NULL) {
        int i;
        for (i = 0; i < num_word_counts; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (i == num_word_counts) {
            initialize_word_count(&word_counts[i]);
            strcpy(word_counts[i].word, word);
            word_counts[i].count = 1;
            num_word_counts++;
        }
        word = strtok(NULL, ",.?!;:");
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_words);
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[100];
    int num_word_counts = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        count_words(line, word_counts, num_word_counts);
    }

    fclose(file);
    print_word_counts(word_counts, num_word_counts);

    return 0;
}