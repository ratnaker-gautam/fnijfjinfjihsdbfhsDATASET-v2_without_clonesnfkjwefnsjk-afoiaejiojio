//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 100

typedef struct {
    char *word;
    int count;
} WordCount;

void process_line(char *line, WordCount *word_counts, int num_word_counts) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        for (int i = 0; i < num_word_counts; i++) {
            if (strcmp(word, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }
        if (num_word_counts >= MAX_NUM_WORDS) {
            break;
        }
        WordCount new_word_count = {word, 1};
        word_counts[num_word_counts++] = new_word_count;
        word = strtok(NULL, " ");
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    int num_word_counts = 0;
    WordCount *word_counts = malloc(MAX_NUM_WORDS * sizeof(WordCount));
    if (word_counts == NULL) {
        printf("Error: could not allocate memory for word counts.\n");
        fclose(input_file);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        process_line(line, word_counts, num_word_counts);
    }

    print_word_counts(word_counts, num_word_counts);

    fclose(input_file);
    free(word_counts);

    return 0;
}