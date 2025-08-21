//Falcon2-11B DATASET v1.0 Category: Word Frequency Counter ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to count the frequency of each word in a given text file
int countWords(FILE *file, int *counts, int max_words) {
    char word[50];
    int word_count[max_words];
    int i, j;

    // Read the entire file into an array
    for (i = 0; i < max_words; i++) {
        fgets(word, sizeof(word), file);
        word[strcspn(word, "\n")] = 0; // Remove newline character
        word_count[i] = 0;
    }

    // Count the frequency of each word
    for (i = 0; i < max_words; i++) {
        for (j = 0; j < max_words; j++) {
            if (strcmp(word, word_count[j]) == 0) {
                word_count[i]++;
            }
        }
    }

    // Print the frequency of each word
    printf("Word\tFrequency\n");
    for (i = 0; i < max_words; i++) {
        printf("%s\t%d\n", word_count[i] == 0? "UNKNOWN" : word_count[i], word_count[i]);
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Open the input file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    // Read the file name from the command line
    char filename[50];
    printf("File name: %s\n", argv[1]);

    // Get the maximum word length from the command line
    int max_words = 10;
    printf("Maximum words: %d\n", max_words);

    // Count the frequency of each word in the file
    int counts[max_words];
    countWords(file, counts, max_words);

    // Close the input file
    fclose(file);

    return 0;
}