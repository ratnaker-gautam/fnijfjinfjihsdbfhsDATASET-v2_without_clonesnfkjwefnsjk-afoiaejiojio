//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1000

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word_counts(const void *a, const void *b) {
    const struct WordCount *wc1 = a;
    const struct WordCount *wc2 = b;
    return strcmp(wc1->word, wc2->word);
}

int main() {
    char line[MAX_LINE_LENGTH];
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    int word_count = 0;
    struct WordCount word_counts[MAX_WORD_COUNT];
    char *word = strtok(NULL, " \t\n\r\f\v,.!?;:\"'()[]{}<>");
    while (word!= NULL) {
        if (word_count >= MAX_WORD_COUNT) {
            printf("Error: Too many unique words in input file\n");
            exit(1);
        }
        strncpy(word_counts[word_count].word, word, MAX_WORD_LENGTH);
        word_counts[word_count].count = 1;
        word_count++;
        word = strtok(NULL, " \t\n\r\f\v,.!?;:\"'()[]{}<>");
    }

    fclose(input_file);

    qsort(word_counts, word_count, sizeof(struct WordCount), compare_word_counts);

    printf("Word Count:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}