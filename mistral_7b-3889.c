//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define WORD_DELIMITERS " ,.!?\n"

void count_words(FILE *file, int *word_count) {
    char line[MAX_LINE_LENGTH];
    char *token;
    int words_in_line = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        token = strtok(line, WORD_DELIMITERS);
        words_in_line = 0;

        while (token != NULL) {
            for (int i = 0; token[i] != '\0'; i++) {
                if (isalnum(token[i])) {
                    words_in_line++;
                    break;
                }
            }

            token = strtok(NULL, WORD_DELIMITERS);
        }

        *word_count += words_in_line;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return 1;
    }

    int total_words = 0;
    count_words(file, &total_words);

    printf("Total words in file: %d\n", total_words);

    fclose(file);
    return 0;
}