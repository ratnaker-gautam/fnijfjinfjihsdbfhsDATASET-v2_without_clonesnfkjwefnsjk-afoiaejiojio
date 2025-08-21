//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

#define MAX_FILENAME_LENGTH 256

void print_usage() {
    printf("Usage: wordcount <filename>\n");
    printf("Counts the number of words in the specified text file.\n");
}

int is_word_char(char c) {
    return (c >= '0' && c <= '9') || (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '\'';
}

int count_words_in_file(FILE *file) {
    int in_word = 0;
    int word_count = 0;
    char c;

    while ((c = fgetc(file)) != EOF) {
        if (is_word_char(c)) {
            if (!in_word) {
                in_word = 1;
                word_count++;
            }
        } else {
            in_word = 0;
        }
    }
    
    return word_count;
}

void process_file(const char *filename) {
    FILE *file;
    if ((file = fopen(filename, "r")) == NULL) {
        perror("Error opening file");
        return;
    }

    int word_count = count_words_in_file(file);
    fclose(file);

    printf("The file '%s' contains %d words.\n", filename, word_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        print_usage();
        return EXIT_FAILURE;
    }

    char filename[MAX_FILENAME_LENGTH];
    snprintf(filename, MAX_FILENAME_LENGTH, "%s", argv[1]);

    process_file(filename);

    return EXIT_SUCCESS;
}