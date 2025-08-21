//Falcon-180B DATASET v1.0 Category: Error handling ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

int is_word(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (!isalpha(str[i])) {
            return 0;
        }
    }
    return 1;
}

void count_words(char *line, int *word_count) {
    char *token = strtok(line, " ");
    while (token!= NULL) {
        if (is_word(token)) {
            (*word_count)++;
        }
        token = strtok(NULL, " ");
    }
}

void process_file(FILE *file, int *line_count, int *word_count) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        (*line_count)++;
        count_words(line, word_count);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Error: Please provide a file name as an argument.\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    int line_count = 0;
    int word_count = 0;

    process_file(file, &line_count, &word_count);

    printf("The file '%s' contains %d lines and %d words.\n", argv[1], line_count, word_count);

    fclose(file);
    return 0;
}