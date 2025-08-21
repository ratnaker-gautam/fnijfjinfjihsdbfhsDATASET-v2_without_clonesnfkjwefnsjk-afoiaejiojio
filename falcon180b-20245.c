//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        word_counts[i].word = NULL;
        word_counts[i].count = 0;
    }
}

void add_word(WordCount *word_counts, char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word == NULL || strcasecmp(word, word_counts[i].word)!= 0) {
            continue;
        }
        word_counts[i].count++;
        break;
    }
}

void print_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].word!= NULL && word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char input_buffer[MAX_WORD_LENGTH];
    char *input_string = NULL;
    size_t input_size = 0;
    WordCount word_counts[MAX_WORDS];
    initialize_word_counts(word_counts);

    while (1) {
        printf("Enter a sentence or type exit to quit: ");
        scanf("%ms", &input_buffer);
        input_size = strlen(input_buffer);
        if (strcmp(input_buffer, "exit") == 0) {
            break;
        }
        input_string = malloc(input_size + 1);
        strcpy(input_string, input_buffer);
        for (char *word = strtok(input_string, ",.?!;:"); word!= NULL; word = strtok(NULL, ",.?!;:")) {
            add_word(word_counts, word);
        }
        free(input_string);
    }

    print_word_counts(word_counts);

    return 0;
}