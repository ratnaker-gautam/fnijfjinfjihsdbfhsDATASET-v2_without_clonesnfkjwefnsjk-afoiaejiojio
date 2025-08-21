//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void tokenize_line(char *line, WordCount *word_counts, int *word_count_total) {
    char *token = strtok(line, " ,.-\n");
    while (token != NULL) {
        to_lowercase(token);
        // Check if the word already exists in the count array
        int found = 0;
        for (int i = 0; i < *word_count_total; i++) {
            if (strcmp(word_counts[i].word, token) == 0) {
                word_counts[i].count++;
                found = 1;
                break;
            }
        }
        // If it is a new word, add it to the list
        if (!found) {
            strcpy(word_counts[*word_count_total].word, token);
            word_counts[*word_count_total].count = 1;
            (*word_count_total)++;
        }
        token = strtok(NULL, " ,.-\n");
    }
}

void sort_word_counts(WordCount *word_counts, int word_count_total) {
    for (int i = 0; i < word_count_total - 1; i++) {
        for (int j = i + 1; j < word_count_total; j++) {
            if (word_counts[i].count < word_counts[j].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }
}

void print_word_counts(WordCount *word_counts, int word_count_total) {
    printf("Word Frequency:\n");
    for (int i = 0; i < word_count_total; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main(void) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_counts[MAX_WORDS];
    int word_count_total = 0;

    // Open the file
    file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    // Read lines from the file and process them
    while (fgets(line, sizeof(line), file)) {
        tokenize_line(line, word_counts, &word_count_total);
    }

    // Close the file
    fclose(file);

    // Sort the words by frequency
    sort_word_counts(word_counts, word_count_total);

    // Print the results
    print_word_counts(word_counts, word_count_total);

    return EXIT_SUCCESS;
}