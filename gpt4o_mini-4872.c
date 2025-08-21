//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int count_words(const char *line) {
    int count = 0;
    char temp_line[MAX_LINE_LENGTH];
    strcpy(temp_line, line);

    char *token = strtok(temp_line, " ");
    while (token) {
        count++;
        token = strtok(NULL, " ");
    }
    return count;
}

void find_unique_words(const char *line, char unique_words[MAX_WORDS][MAX_LINE_LENGTH], int *unique_count) {
    char temp_line[MAX_LINE_LENGTH], *token;
    strcpy(temp_line, line);
    to_lowercase(temp_line);

    token = strtok(temp_line, " ");
    while (token) {
        int exists = 0;
        for (int i = 0; i < *unique_count; i++) {
            if (strcmp(unique_words[i], token) == 0) {
                exists = 1;
                break;
            }
        }
        if (!exists) {
            strcpy(unique_words[*unique_count], token);
            (*unique_count)++;
        }
        token = strtok(NULL, " ");
    }
}

void print_word_count(const char *line) {
    char temp_line[MAX_LINE_LENGTH];
    char unique_words[MAX_WORDS][MAX_LINE_LENGTH];
    int unique_count = 0;

    strcpy(temp_line, line);
    int word_count = count_words(temp_line);

    find_unique_words(line, unique_words, &unique_count);

    printf("Total words: %d\n", word_count);
    printf("Unique words: %d\n", unique_count);
    printf("Unique words:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("%s\n", unique_words[i]);
    }
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        printf("Line %d:\n", line_number);
        print_word_count(line);
        printf("\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    process_file(argv[1]);

    return EXIT_SUCCESS;
}