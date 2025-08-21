//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define BUFFER_SIZE 1024

void count_words(const char *filename) {
    FILE *file = fopen(filename, "r");

    if (file == NULL) {
        perror("Error opening the file");
        return;
    }

    char buffer[BUFFER_SIZE];
    int word_count = 0;
    int char_count = 0;
    int line_count = 0;
    bool in_word = false;

    while (fgets(buffer, BUFFER_SIZE, file)) {
        line_count++;
        char_count += strlen(buffer); 

        for (int i = 0; buffer[i] != '\0'; i++) {
            if (buffer[i] == ' ' || buffer[i] == '\n' || buffer[i] == '\t') {
                if (in_word) {
                    word_count++;
                    in_word = false;
                }
            } else {
                in_word = true;
            }
        }
        
        // If the last character was part of a word
        if (in_word) {
            word_count++;
            in_word = false;
        }
    }

    fclose(file);

    printf("File: %s\n", filename);
    printf("Lines: %d\n", line_count);
    printf("Words: %d\n", word_count);
    printf("Characters: %d\n", char_count);
}

void display_help() {
    printf("Word Count Tool\n");
    printf("Usage: ./wcount <filename>\n");
    printf("This tool counts the number of lines, words, and characters in a specified text file.\n");
    printf("The output will show the counts clearly. Enjoy the peace of understanding your text.\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        display_help();
        return EXIT_FAILURE;
    }

    count_words(argv[1]);

    return EXIT_SUCCESS;
}