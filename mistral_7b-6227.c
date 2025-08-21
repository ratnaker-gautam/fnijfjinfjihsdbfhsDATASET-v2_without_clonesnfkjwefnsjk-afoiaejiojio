//MISTRAL-7B DATASET v1.0 Category: Word Count Tool ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

// Function to check if a character is a word separator
bool is_word_separator(char c) {
    return (isspace((unsigned char)c) || c == '\'' || c == ',' || c == '.' || c == '!' || c == '?' || c == ';' || c == ':' || c == '(' || c == ')' || c == '[' || c == ']' || c == '{' || c == '}');
}

// Function to count words in a string
unsigned int count_words(char *str) {
    unsigned int count = 0;
    if (str != NULL) {
        for (; *str != '\0'; str++) {
            if (!is_word_separator(*str)) {
                if (isspace((unsigned char)*(str - 1)) || *str == *str + 1) {
                    count++;
                }
            }
        }
    }
    return count;
}

int main(int argc, char **argv) {
    int fd, ch;
    char buffer[1024];
    struct stat file_stat;
    unsigned int word_count = 0;

    // Check if the file argument is provided
    if (argc != 2) {
        printf("Usage: %s <file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Open the file in read-only mode
    if ((fd = open(argv[1], O_RDONLY)) < 0) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    // Get file size
    if (fstat(fd, &file_stat) < 0) {
        perror("Error getting file size");
        exit(EXIT_FAILURE);
    }

    // Read the file character by character
    for (long int i = 0; i < file_stat.st_size; i++) {
        if ((ch = read(fd, &buffer, 1)) < 0) {
            perror("Error reading file");
            exit(EXIT_FAILURE);
        }

        // Increment word count if the character is not a word separator
        if (!is_word_separator(buffer[i])) {
            char *start = (char *)&buffer[i];
            while (is_word_separator(*(start++))) {}
            word_count += count_words(start);
        }
    }

    // Close the file
    close(fd);

    // Output the word count
    printf("Word count: %u\n", word_count);

    return EXIT_SUCCESS;
}