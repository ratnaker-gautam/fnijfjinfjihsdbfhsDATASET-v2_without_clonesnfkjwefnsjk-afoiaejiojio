//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].count = 0;
    }
}

void increment_count(WordCount *word_counts, char *word) {
    int hash_value = hash(word);
    word_counts[hash_value].count++;
}

int hash(char *word) {
    int hash_value = 0;
    for (int i = 0; i < strlen(word); i++) {
        hash_value += tolower(word[i]);
    }
    return hash_value % MAX_WORDS;
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char *line = NULL;
    size_t len = 0;
    ssize_t read;
    WordCount word_counts[MAX_WORDS];
    initialize(word_counts);

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        exit(1);
    }

    while ((read = getline(&line, &len, file))!= -1) {
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            increment_count(word_counts, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts(word_counts);

    fclose(file);
    return 0;
}