//GEMINI-pro DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the number of words in a string
int count_words(char *str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == ' ' || str[i] == '\t' || str[i] == '\n') {
            count++;
        }
        i++;
    }
    return count + 1;
}

// Function to count the number of lines in a string
int count_lines(char *str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == '\n') {
            count++;
        }
        i++;
    }
    return count + 1;
}

// Function to count the number of characters in a string
int count_characters(char *str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        count++;
        i++;
    }
    return count;
}

// Function to print the histogram of the characters in a string
void print_histogram(char *str) {
    int i;
    int j;
    int max_count = 0;
    int counts[256];

    // Initialize the counts array
    for (i = 0; i < 256; i++) {
        counts[i] = 0;
    }

    // Count the number of occurrences of each character
    for (i = 0; str[i] != '\0'; i++) {
        counts[str[i]]++;
    }

    // Find the maximum count
    for (i = 0; i < 256; i++) {
        if (counts[i] > max_count) {
            max_count = counts[i];
        }
    }

    // Print the histogram
    for (i = 0; i < 256; i++) {
        printf("%c: ", i);
        for (j = 0; j < counts[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    char *str = "This is a sample text string.";

    printf("Number of words: %d\n", count_words(str));
    printf("Number of lines: %d\n", count_lines(str));
    printf("Number of characters: %d\n", count_characters(str));
    printf("Histogram of characters:\n");
    print_histogram(str);

    return 0;
}