//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define WORD_LENGTH_MAX 20

struct word_count_t {
    char word[WORD_LENGTH_MAX];
    int count;
};

struct word_count_t word_count[MAX_WORDS];
int word_count_size = 0;

void add_word(char* word) {
    for (int i = 0; i < word_count_size; i++) {
        if (strcmp(word_count[i].word, word) == 0) {
            word_count[i].count++;
            return;
        }
    }
    if (word_count_size >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }
    strncpy(word_count[word_count_size].word, word, WORD_LENGTH_MAX);
    word_count[word_count_size].count = 1;
    word_count_size++;
}

void print_word_counts() {
    printf("Word Counts:\n");
    for (int i = 0; i < word_count_size; i++) {
        printf("%s: %d\n", word_count[i].word, word_count[i].count);
    }
}

int main() {
    char input_buffer[WORD_LENGTH_MAX];
    while (fgets(input_buffer, WORD_LENGTH_MAX, stdin)!= NULL) {
        char* word = strtok(input_buffer, ",.!?;:\"'");
        while (word!= NULL) {
            char* temp_word = strtok(word, ",.!?;:\"'");
            if (temp_word!= NULL) {
                add_word(temp_word);
            }
            word = strtok(NULL, ",.!?;:\"'");
        }
    }
    print_word_counts();
    return 0;
}