//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordCount;

void init_word_count(WordCount *word_count) {
    word_count->word = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
    word_count->count = 0;
}

void update_word_count(WordCount *word_count, char *word) {
    if (strlen(word) > MAX_WORD_LENGTH) {
        printf("Error: Word is too long.\n");
        exit(1);
    }
    strcpy(word_count->word, word);
    word_count->count++;
}

void print_word_count(WordCount *word_count) {
    printf("%s: %d\n", word_count->word, word_count->count);
}

void free_word_count(WordCount *word_count) {
    free(word_count->word);
}

int main() {
    FILE *input_file;
    char input_buffer[MAX_WORD_LENGTH];
    char *token;
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_buffer, MAX_WORD_LENGTH, input_file)!= NULL) {
        token = strtok(input_buffer, ",.?!;:");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS) {
                printf("Error: Too many words.\n");
                exit(1);
            }
            init_word_count(&word_counts[num_words]);
            update_word_count(&word_counts[num_words], token);
            num_words++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(input_file);

    printf("Word counts:\n");
    for (int i = 0; i < num_words; i++) {
        print_word_count(&word_counts[i]);
    }

    for (int i = 0; i < num_words; i++) {
        free_word_count(&word_counts[i]);
    }

    return 0;
}