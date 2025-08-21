//Falcon-180B DATASET v1.0 Category: Text processing ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORDS 1000

typedef struct {
    char *word;
    int count;
} WordCount;

bool is_alpha(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

void process_line(char *line, WordCount *word_counts) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        if (is_alpha(word[0]) && strlen(word) > 1) {
            int i = 0;
            while (i < MAX_WORDS && word_counts[i].word!= NULL) {
                i++;
            }
            if (i < MAX_WORDS) {
                word_counts[i].word = strdup(word);
                word_counts[i].count = 1;
            } else {
                printf("Too many words!\n");
            }
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word!= NULL) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORDS] = {{NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}, {NULL, 0}};

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Could not open input file!\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        process_line(line, word_counts);
    }

    fclose(input_file);

    print_word_counts(word_counts);

    return 0;
}