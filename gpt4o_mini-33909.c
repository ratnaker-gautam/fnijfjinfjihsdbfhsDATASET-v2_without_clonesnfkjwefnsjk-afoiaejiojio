//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS_IN_LINE 100

void to_lower_case(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void extract_words(char *line, char (*words)[MAX_WORD_LENGTH], int *word_count) {
    char *token = strtok(line, " \t\n");
    *word_count = 0;

    while (token != NULL) {
        if (*word_count < MAX_WORDS_IN_LINE) {
            strncpy(words[*word_count], token, MAX_WORD_LENGTH);
            words[*word_count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
            (*word_count)++;
        }
        token = strtok(NULL, " \t\n");
    }
}

void count_word_frequency(char (*words)[MAX_WORD_LENGTH], int word_count, int *word_freq, char (*unique_words)[MAX_WORD_LENGTH], int *unique_count) {
    for (int i = 0; i < word_count; i++) {
        int j;
        for (j = 0; j < *unique_count; j++) {
            if (strcmp(words[i], unique_words[j]) == 0) {
                word_freq[j]++;
                break;
            }
        }
        if (j == *unique_count) {
            strcpy(unique_words[*unique_count], words[i]);
            word_freq[*unique_count] = 1;
            (*unique_count)++;
        }
    }
}

void print_word_frequency(char (*unique_words)[MAX_WORD_LENGTH], int *word_freq, int unique_count) {
    printf("Word Frequency:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("%s: %d\n", unique_words[i], word_freq[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS_IN_LINE][MAX_WORD_LENGTH];
    char unique_words[MAX_WORDS_IN_LINE][MAX_WORD_LENGTH];
    int word_freq[MAX_WORDS_IN_LINE] = {0};
    int unique_count = 0;

    while (fgets(line, sizeof(line), file)) {
        to_lower_case(line);
        int word_count = 0;
        extract_words(line, words, &word_count);
        count_word_frequency(words, word_count, word_freq, unique_words, &unique_count);
    }

    fclose(file);
    print_word_frequency(unique_words, word_freq, unique_count);

    return EXIT_SUCCESS;
}