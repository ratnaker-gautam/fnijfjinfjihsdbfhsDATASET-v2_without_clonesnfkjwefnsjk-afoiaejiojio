//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

// Function to check if a character is part of a word
int is_word_char(char c) {
    return isalnum(c) || c == '\'' || c == '-';
}

// Function to count words in a file
int count_words(FILE *file) {
    int word_count = 0;
    int in_word = 0;
    char c;

    while ((c = fgetc(file)) != EOF) {
        if (is_word_char(c)) {
            if (!in_word) {
                in_word = 1;  // Found the start of a word
                word_count++;
            }
        } else {
            in_word = 0;  // Not a part of a word anymore
        }
    }
  
    return word_count;
}

int main(int argc, char *argv[]) {
    // Check if the user provided a filename
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file for reading
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Count the words in the file
    int total_words = count_words(file);
    printf("Total words in file '%s': %d\n", argv[1], total_words);

    // Close the file
    fclose(file);
    
    return EXIT_SUCCESS;
}