//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
    char* word;
    int count;
} WordCount;

void initialize_word_count_table(WordCount* table, int size) {
    for (int i = 0; i < size; i++) {
        table[i].word = NULL;
        table[i].count = 0;
    }
}

int compare_words(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void add_word_to_table(WordCount* table, int size, char* word) {
    int index = 0;
    while (table[index].word!= NULL && strcmp(table[index].word, word)!= 0) {
        index++;
    }
    if (table[index].word == NULL) {
        table[index].word = word;
        table[index].count = 1;
    } else {
        table[index].count++;
    }
}

void print_word_count_table(WordCount* table, int size) {
    qsort(table, size, sizeof(WordCount), compare_words);
    for (int i = 0; i < size; i++) {
        if (table[i].word!= NULL) {
            printf("%s: %d\n", table[i].word, table[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Error: Please provide a file path.\n");
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount table[MAX_LINE_LENGTH];
    initialize_word_count_table(table, MAX_LINE_LENGTH);

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char* word = strtok(line, " ");
        while (word!= NULL) {
            add_word_to_table(table, MAX_LINE_LENGTH, word);
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    print_word_count_table(table, MAX_LINE_LENGTH);

    return 0;
}