//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000 // Define a maximum length for each line
#define WORD_DELIMITERS " \n\t,.!?;:\"()[]{}<>"

int is_word_character(char c) {
    return !strchr(WORD_DELIMITERS, c);
}

int count_words(const char *line) {
    int count = 0;
    int in_word = 0;

    for (size_t i = 0; i < strlen(line); i++) {
        if (is_word_character(line[i])) {
            if (!in_word) {
                in_word = 1;
                count++;
            }
        } else {
            in_word = 0;
        }
    }

    return count;
}

void process_file(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return;
    }

    char line[MAX_LENGTH];
    int total_words = 0;
    int line_number = 0;

    while (fgets(line, MAX_LENGTH, file)) {
        line_number++;
        int word_count = count_words(line);
        total_words += word_count;

        printf("Line %d: %d words\n", line_number, word_count);
    }

    printf("Total words in file: %d\n", total_words);
    fclose(file);
}

void display_help() {
    printf("C Word Count Tool\n");
    printf("Usage: ./wordcount <filename>\n");
    printf("Counts the number of words in a specified file.\n");
}

int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc != 2) {
        display_help();
        return 1;
    }

    process_file(argv[1]);
    return 0;
}