//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

typedef struct {
    Word *words[MAX_WORDS];
    int num_words;
} InvertedIndex;

int compare_words(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void add_word(InvertedIndex *index, char *word) {
    int i;
    for (i = 0; i < index->num_words; i++) {
        if (strcmp(index->words[i]->word, word) == 0) {
            index->words[i]->count++;
            return;
        }
    }
    if (index->num_words >= MAX_WORDS) {
        printf("Error: Index is full.\n");
        exit(1);
    }
    index->words[index->num_words] = malloc(sizeof(Word));
    strcpy(index->words[index->num_words]->word, word);
    index->words[index->num_words]->count = 1;
    index->num_words++;
}

void print_index(InvertedIndex *index) {
    qsort(index->words, index->num_words, sizeof(Word *), compare_words);
    printf("Index:\n");
    for (int i = 0; i < index->num_words; i++) {
        printf("%s: %d\n", index->words[i]->word, index->words[i]->count);
    }
}

int main() {
    char line[MAX_WORD_LEN];
    InvertedIndex index = {0};

    while (fgets(line, MAX_WORD_LEN, stdin)!= NULL) {
        char *word = strtok(line, " \t\r\n");
        while (word!= NULL) {
            add_word(&index, word);
            word = strtok(NULL, " \t\r\n");
        }
    }

    print_index(&index);

    return 0;
}