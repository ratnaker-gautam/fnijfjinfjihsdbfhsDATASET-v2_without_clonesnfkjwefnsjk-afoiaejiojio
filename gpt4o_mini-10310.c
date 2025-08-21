//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char *word;
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

int is_alpha_numeric(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9');
}

void process_line(char *line, WordCount *word_counts, int *word_count_size) {
    char *token;
    char *delimiters = " \t\n,.!?:;\"'()";
    token = strtok(line, delimiters);

    while (token != NULL) {
        // Normalize the word
        to_lowercase(token);
        
        // Check if the word is valid
        if (strlen(token) > 0 && strlen(token) < MAX_WORD_LENGTH) {
            int found = 0;

            for (int i = 0; i < *word_count_size; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    found = 1;
                    break;
                }
            }

            // If new word, add to the list
            if (!found) {
                word_counts[*word_count_size].word = strdup(token);
                word_counts[*word_count_size].count = 1;
                (*word_count_size)++;
            }
        }
        token = strtok(NULL, delimiters);
    }
}

void print_word_counts(WordCount *word_counts, int word_count_size) {
    for (int i = 0; i < word_count_size; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        free(word_counts[i].word);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORDS];
    int word_count_size = 0;

    while (fgets(line, sizeof(line), file)) {
        process_line(line, word_counts, &word_count_size);
    }

    fclose(file);

    // Sort the words by count using a simple bubble sort for simplicity
    for (int i = 0; i < word_count_size - 1; i++) {
        for (int j = 0; j < word_count_size - i - 1; j++) {
            if (word_counts[j].count < word_counts[j + 1].count) {
                WordCount temp = word_counts[j];
                word_counts[j] = word_counts[j + 1];
                word_counts[j + 1] = temp;
            }
        }
    }

    printf("\nWord Counts:\n");
    print_word_counts(word_counts, word_count_size);

    return EXIT_SUCCESS;
}