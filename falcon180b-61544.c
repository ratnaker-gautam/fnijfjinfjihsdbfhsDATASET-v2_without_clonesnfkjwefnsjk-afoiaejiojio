//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

void initialize_word_count(WordCount *word_count) {
    word_count->word = NULL;
    word_count->count = 0;
}

void increment_word_count(WordCount *word_count) {
    word_count->count++;
}

void decrement_word_count(WordCount *word_count) {
    word_count->count--;
}

int compare_word_counts(const void *a, const void *b) {
    const WordCount *word_count_a = (const WordCount *) a;
    const WordCount *word_count_b = (const WordCount *) b;

    if (word_count_a->count > word_count_b->count) {
        return -1;
    } else if (word_count_a->count < word_count_b->count) {
        return 1;
    } else {
        return 0;
    }
}

void print_word_counts(WordCount *word_counts, int num_word_counts) {
    qsort(word_counts, num_word_counts, sizeof(WordCount), compare_word_counts);

    for (int i = 0; i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void process_line(char *line, WordCount *word_counts, int num_word_counts) {
    char *token = strtok(line, " ");

    while (token!= NULL) {
        int word_index = 0;

        for (int i = 0; i < num_word_counts; i++) {
            if (strcmp(token, word_counts[i].word) == 0) {
                increment_word_count(&word_counts[i]);
                break;
            }

            if (word_counts[i].word == NULL) {
                word_counts[i].word = strdup(token);
                initialize_word_count(&word_counts[i]);
                num_word_counts++;
                break;
            }

            word_index++;
        }

        token = strtok(NULL, " ");
    }
}

void process_file(FILE *file, WordCount *word_counts, int num_word_counts) {
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, word_counts, num_word_counts);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    WordCount word_counts[MAX_WORD_LENGTH];
    int num_word_counts = 0;

    process_file(file, word_counts, num_word_counts);

    print_word_counts(word_counts, num_word_counts);

    fclose(file);

    return 0;
}