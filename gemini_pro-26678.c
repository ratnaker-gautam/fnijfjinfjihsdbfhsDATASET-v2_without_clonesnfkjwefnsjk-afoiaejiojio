//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store word and its count
typedef struct {
    char *word;
    int count;
} WordCount;

// Function to compare two WordCount structures by word
int compare_wordcount(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;
    return strcmp(wc1->word, wc2->word);
}

// Function to count words in a file
int count_words(const char *filename, WordCount **wordcounts) {
    // Open file for reading
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("fopen");
        return -1;
    }

    // Initialize word count array
    *wordcounts = malloc(sizeof(WordCount) * 1000);
    int wordcount_size = 1000;
    int wordcount_index = 0;

    // Read file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Split line into words
        char *words[100];
        int word_index = 0;
        char *word = strtok(line, " ,;.");
        while (word) {
            // Convert word to lowercase
            for (int i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }

            // Check if word is already in word count array
            int found = 0;
            for (int i = 0; i < wordcount_index; i++) {
                if (strcmp(word, (*wordcounts)[i].word) == 0) {
                    (*wordcounts)[i].count++;
                    found = 1;
                    break;
                }
            }

            // If word is not in word count array, add it
            if (!found) {
                if (wordcount_index == wordcount_size) {
                    // Reallocate word count array
                    wordcount_size *= 2;
                    *wordcounts = realloc(*wordcounts, sizeof(WordCount) * wordcount_size);
                }
                (*wordcounts)[wordcount_index].word = strdup(word);
                (*wordcounts)[wordcount_index].count = 1;
                wordcount_index++;
            }

            // Get next word
            word = strtok(NULL, " ,;.");
            word_index++;
        }
    }

    // Close file
    fclose(file);

    // Sort word count array by word
    qsort(*wordcounts, wordcount_index, sizeof(WordCount), compare_wordcount);

    // Return number of words in file
    return wordcount_index;
}

// Function to print word count array
void print_wordcount(WordCount *wordcounts, int wordcount_index) {
    for (int i = 0; i < wordcount_index; i++) {
        printf("%s: %d\n", wordcounts[i].word, wordcounts[i].count);
    }
}

// Main function
int main(int argc, char *argv[]) {
    // Check if filename is provided
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    // Count words in file
    WordCount *wordcounts;
    int wordcount_index = count_words(argv[1], &wordcounts);
    if (wordcount_index == -1) {
        return -1;
    }

    // Print word count array
    print_wordcount(wordcounts, wordcount_index);

    // Free memory allocated for word count array
    for (int i = 0; i < wordcount_index; i++) {
        free(wordcounts[i].word);
    }
    free(wordcounts);

    return 0;
}