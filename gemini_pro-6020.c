//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Structure to store the word and its count
typedef struct word_count {
    char *word;
    int count;
} word_count;

// Function to compare two word_count structures by word
int compare_word_count(const void *a, const void *b) {
    const word_count *wa = (const word_count *)a;
    const word_count *wb = (const word_count *)b;
    return strcmp(wa->word, wb->word);
}

// Function to count the words in a file
int count_words(FILE *fp, word_count **words) {
    char buffer[1024];
    int word_count = 0;
    while (fgets(buffer, sizeof(buffer), fp)) {
        char *word = strtok(buffer, " \t\n");
        while (word) {
            // Convert word to lowercase
            for (char *c = word; *c; c++) {
                *c = tolower(*c);
            }

            // Find the word in the array of words
            int i;
            for (i = 0; i < word_count; i++) {
                if (strcmp(word, (*words)[i].word) == 0) {
                    break;
                }
            }

            // If the word was not found, add it to the array
            if (i == word_count) {
                *words = realloc(*words, (word_count + 1) * sizeof(word_count));
                (*words)[word_count].word = strdup(word);
                (*words)[word_count].count = 0;
            }

            // Increment the count of the word
            (*words)[i].count++;
            word = strtok(NULL, " \t\n");
        }
    }
    return word_count;
}

// Function to print the word counts
void print_word_counts(word_count *words, int word_count) {
    // Sort the words by count
    qsort(words, word_count, sizeof(word_count), compare_word_count);

    // Print the word counts
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

// Main function
int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Allocate memory for the array of word counts
    word_count *words = NULL;

    // Count the words in the file
    int word_count = count_words(fp, &words);

    // Close the file
    fclose(fp);

    // Print the word counts
    print_word_counts(words, word_count);

    // Free the memory allocated for the array of word counts
    for (int i = 0; i < word_count; i++) {
        free(words[i].word);
    }
    free(words);

    return EXIT_SUCCESS;
}