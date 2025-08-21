//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define WORDS_PER_PAGE 20
#define PAGES_PER_FILE 10

int main() {
    // Initialize word count and page count
    int words = 0;
    int pages = 0;

    // Read input file
    FILE *file = fopen("input.txt", "r");
    if (file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    // Read lines from input file
    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Count words in line
        int word_count = count_words(line);
        words += word_count;

        // Check if current page is full
        if (words >= WORDS_PER_PAGE) {
            // Start new page
            pages++;
            words = 0;
        }
    }

    // Print word count and page count
    printf("Word count: %d\n", words);
    printf("Page count: %d\n", pages);

    // Close input file
    fclose(file);

    return 0;
}

// Count words in a line
int count_words(char *line) {
    int word_count = 0;

    // Iterate over each character in the line
    for (char *ptr = line; *ptr != '\0'; ptr++) {
        // Check if current character is a word boundary
        if (isalpha(*ptr) || isdigit(*ptr) || *ptr == ' ' || *ptr == '\t') {
            // Increment word count
            word_count++;
        }
    }

    return word_count;
}