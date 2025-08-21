//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_count_table(WordCount *table) {
    for (int i = 0; i < MAX_NUM_WORDS; i++) {
        table[i].count = 0;
    }
}

int compare_words(const void *a, const void *b) {
    const WordCount *word1 = (const WordCount *)a;
    const WordCount *word2 = (const WordCount *)b;
    return strcmp(word1->word, word2->word);
}

void count_words(const char *filename, WordCount *table) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    char word[MAX_WORD_LENGTH];
    int num_words = 0;

    while (fscanf(file, "%s", word)!= EOF) {
        if (num_words >= MAX_NUM_WORDS) {
            printf("Error: too many words in file\n");
            exit(1);
        }

        WordCount *word_entry = bsearch(word, table, MAX_NUM_WORDS, sizeof(WordCount), compare_words);
        if (word_entry == NULL) {
            strcpy(word_entry->word, word);
            table[num_words++] = *word_entry;
        } else {
            word_entry->count++;
        }
    }

    qsort(table, num_words, sizeof(WordCount), compare_words);

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", table[i].word, table[i].count);
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    WordCount table[MAX_NUM_WORDS];
    initialize_word_count_table(table);

    count_words(argv[1], table);

    return 0;
}