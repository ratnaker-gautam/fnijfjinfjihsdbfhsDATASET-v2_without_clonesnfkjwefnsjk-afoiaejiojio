//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256
#define BUFF_SIZE 1024

void count_words(FILE *file, long *word_count, long *line_count);
void clean_buffer(char *buffer);
void display_counts(long word_count, long line_count);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    long word_count = 0;
    long line_count = 0;

    count_words(file, &word_count, &line_count);
    fclose(file);

    display_counts(word_count, line_count);
    return EXIT_SUCCESS;
}

void count_words(FILE *file, long *word_count, long *line_count) {
    char buffer[BUFF_SIZE];
    char *token;

    while (fgets(buffer, sizeof(buffer), file)) {
        (*line_count)++;
        clean_buffer(buffer);
        token = strtok(buffer, " \t\n");
        
        while (token != NULL) {
            (*word_count)++;
            token = strtok(NULL, " \t\n");
        }
    }
}

void clean_buffer(char *buffer) {
    for (int i = 0; buffer[i]; i++) {
        if (buffer[i] < 32 || buffer[i] > 126) {
            buffer[i] = ' ';
        }
    }
}

void display_counts(long word_count, long line_count) {
    printf("Word Count: %ld\n", word_count);
    printf("Line Count: %ld\n", line_count);
}