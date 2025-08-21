//Code Llama-13B DATASET v1.0 Category: Word Frequency Counter ; Style: high level of detail
#include <stdio.h>
    #include <string.h>
    #include <stdlib.h>

    // Define a structure to store word frequency
    typedef struct {
        char *word;
        int frequency;
    } WordFrequency;

    // Define a function to compare two WordFrequency structures
    int compare(const void *a, const void *b) {
        const WordFrequency *wfa = (const WordFrequency *) a;
        const WordFrequency *wfb = (const WordFrequency *) b;
        return wfb->frequency - wfa->frequency;
    }

    int main() {
        // Initialize variables
        char *line = NULL;
        size_t len = 0;
        ssize_t read;
        int count = 0;
        WordFrequency *word_freqs = NULL;
        int word_freqs_size = 0;
        int word_freqs_capacity = 0;

        // Read from standard input
        while ((read = getline(&line, &len, stdin)) != -1) {
            // Split the line into words
            char *word = strtok(line, " ");
            while (word != NULL) {
                // Check if the word is already in the array
                int found = 0;
                for (int i = 0; i < count; i++) {
                    if (strcmp(word_freqs[i].word, word) == 0) {
                        word_freqs[i].frequency++;
                        found = 1;
                        break;
                    }
                }

                // If the word is not already in the array, add it
                if (!found) {
                    // Reallocate the array if necessary
                    if (count >= word_freqs_capacity) {
                        word_freqs_capacity *= 2;
                        word_freqs = realloc(word_freqs, word_freqs_capacity * sizeof(WordFrequency));
                    }

                    // Add the word to the array
                    word_freqs[count].word = word;
                    word_freqs[count].frequency = 1;
                    count++;
                }

                // Get the next word
                word = strtok(NULL, " ");
            }
        }

        // Sort the array by frequency
        qsort(word_freqs, count, sizeof(WordFrequency), compare);

        // Print the sorted array
        for (int i = 0; i < count; i++) {
            printf("%s: %d\n", word_freqs[i].word, word_freqs[i].frequency);
        }

        // Free the array and line buffer
        free(word_freqs);
        free(line);

        return 0;
    }