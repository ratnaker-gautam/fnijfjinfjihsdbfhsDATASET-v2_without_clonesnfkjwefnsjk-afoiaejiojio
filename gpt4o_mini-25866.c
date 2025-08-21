//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LINES 100

void to_uppercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = toupper(line[i]);
    }
}

void to_lowercase(char *line) {
    for (int i = 0; line[i]; i++) {
        line[i] = tolower(line[i]);
    }
}

void count_words(char *line, int *word_count) {
    char *token = strtok(line, " \t\n");
    while (token != NULL) {
        (*word_count)++;
        token = strtok(NULL, " \t\n");
    }
}

void reverse_line(char *line) {
    int n = strlen(line);
    for (int i = 0; i < n / 2; i++) {
        char temp = line[i];
        line[i] = line[n - i - 1];
        line[n - i - 1] = temp;
    }
}

void process_text_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char *lines[MAX_LINES];
    int line_count = 0;

    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, file) && line_count < MAX_LINES) {
        lines[line_count] = strdup(buffer);
        line_count++;
    }
    fclose(file);

    printf("Original Lines:\n");
    for (int i = 0; i < line_count; i++) {
        printf("%d: %s", i + 1, lines[i]);
    }

    printf("\nUppercase Lines:\n");
    for (int i = 0; i < line_count; i++) {
        char *uppercase_line = strdup(lines[i]);
        to_uppercase(uppercase_line);
        printf("%d: %s", i + 1, uppercase_line);
        free(uppercase_line);
    }

    printf("\nLowercase Lines:\n");
    for (int i = 0; i < line_count; i++) {
        char *lowercase_line = strdup(lines[i]);
        to_lowercase(lowercase_line);
        printf("%d: %s", i + 1, lowercase_line);
        free(lowercase_line);
    }

    printf("\nWord Count:\n");
    for (int i = 0; i < line_count; i++) {
        int word_count = 0;
        char *line_copy = strdup(lines[i]);
        count_words(line_copy, &word_count);
        printf("%d: %d words\n", i + 1, word_count);
        free(line_copy);
    }

    printf("\nReversed Lines:\n");
    for (int i = 0; i < line_count; i++) {
        char *reversed_line = strdup(lines[i]);
        reverse_line(reversed_line);
        printf("%d: %s", i + 1, reversed_line);
        free(reversed_line);
    }

    for (int i = 0; i < line_count; i++) {
        free(lines[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    process_text_file(argv[1]);

    return 0;
}