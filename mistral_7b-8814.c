//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS_IN_LINE 10

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS_IN_LINE][MAX_LINE_LENGTH];
    int num_lines = 0, num_apples = 0;
    int num_words_in_line = 0;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file) != NULL) {
        num_lines++;

        num_words_in_line = 0;
        char *token = strtok(line, " ");
        while (token != NULL) {
            strcpy(words[num_words_in_line], token);
            num_words_in_line++;

            if (strcmp(words[num_words_in_line - 1], "apple") == 0) {
                num_apples++;
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(file);

    printf("Number of lines: %d\n", num_lines);
    printf("Number of occurrences of the word 'apple': %d\n", num_apples);

    return 0;
}