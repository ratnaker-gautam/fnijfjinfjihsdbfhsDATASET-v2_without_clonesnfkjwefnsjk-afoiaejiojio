//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 512

// Function prototypes
void count_words_in_file(const char* filename);
int is_word_char(char c);

int main(int argc, char *argv[]) {
    // Check if the filename is provided
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Count words in the specified file
    count_words_in_file(argv[1]);

    return EXIT_SUCCESS;
}

// Function to count words from a file
void count_words_in_file(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int word_count = 0;
    int in_word = 0;

    // Read each line from the file
    while (fgets(line, sizeof(line), file) != NULL) {
        for (int i = 0; line[i] != '\0'; i++) {
            if (is_word_char(line[i])) {
                if (!in_word) {
                    in_word = 1; // Found the start of a word
                    word_count++;
                }
            } else {
                in_word = 0; // Found a separator, end of a word
            }
        }
    }

    fclose(file);

    // Output the total word count
    printf("Total words in file '%s': %d\n", filename, word_count);
}

// Function that returns 1 if the character is part of a word
int is_word_char(char c) {
    return isalpha(c) || c == '\'' || c == '-'; // Allow letters, apostrophes, and hyphens
}