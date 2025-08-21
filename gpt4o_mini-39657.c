//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 500

void clean_and_split_line(char *line, char words[][MAX_WORD_LENGTH], int *word_count) {
    char *token;
    *word_count = 0;

    // Remove newline character from the end of line
    line[strcspn(line, "\n")] = '\0';
    
    // Tokenize the line
    token = strtok(line, " ");
    while (token != NULL && *word_count < MAX_WORDS) {
        strncpy(words[*word_count], token, MAX_WORD_LENGTH);
        words[*word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
        (*word_count)++;
        token = strtok(NULL, " ");
    }
}

void print_word_frequencies(char words[][MAX_WORD_LENGTH], int word_count) {
    char unique_words[MAX_WORDS][MAX_WORD_LENGTH];
    int frequencies[MAX_WORDS] = {0};
    int unique_word_count = 0;

    for (int i = 0; i < word_count; i++) {
        int found = 0;
        for (int j = 0; j < unique_word_count; j++) {
            if (strcmp(words[i], unique_words[j]) == 0) {
                frequencies[j]++;
                found = 1;
                break;
            }
        }
        if (!found) {
            strncpy(unique_words[unique_word_count], words[i], MAX_WORD_LENGTH);
            unique_words[unique_word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
            frequencies[unique_word_count] = 1;
            unique_word_count++;
        }
    }

    printf("Word Frequencies:\n");
    for (int i = 0; i < unique_word_count; i++) {
        printf("%s: %d\n", unique_words[i], frequencies[i]);
    }
}

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char) str[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Failed to open file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int total_word_count = 0;

    while (fgets(line, sizeof(line), file)) {
        to_lowercase(line); // Normalize case for uniformity
        clean_and_split_line(line, words + total_word_count, &total_word_count);
    }

    fclose(file);
    print_word_frequencies(words, total_word_count);

    return EXIT_SUCCESS;
}