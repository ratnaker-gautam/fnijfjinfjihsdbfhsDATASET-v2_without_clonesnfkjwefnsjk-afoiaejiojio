//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a word and its count
typedef struct word_count {
    char *word;
    int count;
} word_count;

// Function to compare two word_count structures by count
int cmpfunc(const void *a, const void *b) {
    const word_count *wa = (const word_count *)a;
    const word_count *wb = (const word_count *)b;

    return wb->count - wa->count;
}

int main(int argc, char **argv) {
    // Check if a filename was provided
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Open the file for reading
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    // Allocate memory for the words and counts
    int num_words = 100;
    word_count *words = malloc(num_words * sizeof(word_count));
    if (words == NULL) {
        printf("Error allocating memory for words\n");
        fclose(file);
        return 1;
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Remove any non-alphabetic characters from the word
            char *ptr = token;
            while (*ptr != '\0') {
                if (!isalpha(*ptr)) {
                    *ptr = '\0';
                    break;
                }
                ptr++;
            }

            // Convert the word to lowercase
            for (ptr = token; *ptr != '\0'; ptr++) {
                *ptr = tolower(*ptr);
            }

            // Find the word in the list of words
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    break;
                }
            }

            // If the word is not in the list, add it
            if (i == num_words) {
                if (num_words == 100) {
                    // Reallocate memory for the words and counts
                    num_words *= 2;
                    words = realloc(words, num_words * sizeof(word_count));
                    if (words == NULL) {
                        printf("Error reallocating memory for words\n");
                        fclose(file);
                        return 1;
                    }
                }

                words[i].word = strdup(token);
                words[i].count = 1;
            } else {
                // Increment the count of the word
                words[i].count++;
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(file);

    // Sort the words by count
    qsort(words, num_words, sizeof(word_count), cmpfunc);

    // Print the words and their counts
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    // Free the memory allocated for the words and counts
    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);

    return 0;
}