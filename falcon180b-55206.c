//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char *word;
    int count;
} WordCount;

void add_word(char *word, int count, WordCount *word_counts, int *num_words) {
    if (*num_words >= MAX_WORDS) {
        printf("Error: maximum number of words reached.\n");
        exit(1);
    }
    int i;
    for (i = 0; i < *num_words; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count += count;
            return;
        }
    }
    word_counts[*num_words].word = strdup(word);
    word_counts[*num_words].count = count;
    (*num_words)++;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }
    char line[MAX_WORD_LEN];
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            add_word(word, 1, word_counts, &num_words);
            word = strtok(NULL, ",.!?;:");
        }
    }
    fclose(file);
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }
    return 0;
}