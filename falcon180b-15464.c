//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100

struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_count[MAX_WORD_COUNT];

int word_count_size = 0;

void add_word(char* word) {
    for (int i = 0; i < word_count_size; i++) {
        if (strcmp(word_count[i].word, word) == 0) {
            word_count[i].count++;
            return;
        }
    }
    if (word_count_size >= MAX_WORD_COUNT) {
        printf("Error: Too many unique words!\n");
        exit(1);
    }
    strcpy(word_count[word_count_size].word, word);
    word_count[word_count_size].count = 1;
    word_count_size++;
}

void print_word_counts() {
    printf("Word\tCount\n");
    for (int i = 0; i < word_count_size; i++) {
        printf("%s\t%d\n", word_count[i].word, word_count[i].count);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char* word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, ",.!?;:");
        }
    }
    print_word_counts();
    return 0;
}