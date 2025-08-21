//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Custom data structure to hold word frequencies
typedef struct WordFrequency {
    char* word;
    int count;
} WordFrequency;

// Initialize a new WordFrequency struct
WordFrequency* new_word_frequency(char* word) {
    WordFrequency* wf = (WordFrequency*) malloc(sizeof(WordFrequency));
    wf->word = strdup(word);
    wf->count = 0;
    return wf;
}

// Add a word to a WordFrequency struct
void add_word(WordFrequency* wf, char* word) {
    if (strcmp(wf->word, word) == 0) {
        wf->count++;
    }
}

// Create a new WordFrequency array
WordFrequency** new_word_frequency_array(int size) {
    WordFrequency** wfa = (WordFrequency**) malloc(sizeof(WordFrequency*) * size);
    return wfa;
}

// Add a WordFrequency to a WordFrequency array
void add_word_frequency_to_array(WordFrequency** wfa, int* size, WordFrequency* wf) {
    wfa[*size] = wf;
    (*size)++;
}

// Sort a WordFrequency array by count
void sort_word_frequency_array(WordFrequency** wfa, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (wfa[i]->count < wfa[j]->count) {
                WordFrequency* temp = wfa[i];
                wfa[i] = wfa[j];
                wfa[j] = temp;
            }
        }
    }
}

// Print a WordFrequency array
void print_word_frequency_array(WordFrequency** wfa, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wfa[i]->word, wfa[i]->count);
    }
}

// Free a WordFrequency array
void free_word_frequency_array(WordFrequency** wfa, int size) {
    for (int i = 0; i < size; i++) {
        free(wfa[i]);
    }
    free(wfa);
}

// Main function
int main(int argc, char** argv) {
    // Check if a file name was provided
    if (argc < 2) {
        printf("Usage: %s <file name>\n", argv[0]);
        return 1;
    }

    // Open the file
    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    // Create a WordFrequency array
    WordFrequency** wfa = new_word_frequency_array(1000);
    int size = 0;

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Split the line into words
        char* word = strtok(line, " ");
        while (word != NULL) {
            // Create a new WordFrequency for the word if it doesn't exist
            WordFrequency* wf = NULL;
            for (int i = 0; i < size; i++) {
                if (strcmp(wfa[i]->word, word) == 0) {
                    wf = wfa[i];
                    break;
                }
            }
            if (wf == NULL) {
                wf = new_word_frequency(word);
                add_word_frequency_to_array(wfa, &size, wf);
            }

            // Add the word to the WordFrequency
            add_word(wf, word);

            // Get the next word
            word = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(fp);

    // Sort the WordFrequency array
    sort_word_frequency_array(wfa, size);

    // Print the WordFrequency array
    print_word_frequency_array(wfa, size);

    // Free the WordFrequency array
    free_word_frequency_array(wfa, size);

    return 0;
}