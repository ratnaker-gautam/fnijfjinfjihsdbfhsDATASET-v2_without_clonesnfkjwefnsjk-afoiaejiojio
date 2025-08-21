//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Data structures for storing word counts and their frequencies.
typedef struct WordCount {
    char *word;
    int count;
} WordCount;

typedef struct Frequency {
    int count;
    WordCount **words;
} Frequency;

// Function prototypes for various operations.
WordCount *createWordCount(char *word);
void destroyWordCount(WordCount *wc);
Frequency *createFrequency(int count);
void destroyFrequency(Frequency *freq);
void insertWordCount(Frequency *freq, WordCount *wc);
int compareWordCounts(const void *a, const void *b);
void printWordCounts(Frequency *freq);

// Main function to drive the program.
int main(int argc, char **argv) {
    // Check for proper usage.
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <text file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the text file for reading.
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Initialize the frequency table and total word count.
    Frequency *freq = createFrequency(0);
    int totalWords = 0;

    // Read the text file line by line.
    char line[1024];
    while (fgets(line, sizeof(line), fp)) {
        // Tokenize the line into words.
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            // Remove any punctuation from the word.
            int i;
            for (i = 0; token[i] != '\0'; i++) {
                if (ispunct(token[i])) {
                    token[i] = '\0';
                    break;
                }
            }

            // Create a new word count or update the existing one.
            WordCount *wc = createWordCount(token);
            if (wc == NULL) {
                fprintf(stderr, "Error: out of memory\n");
                destroyFrequency(freq);
                fclose(fp);
                return EXIT_FAILURE;
            }
            wc->count++;
            totalWords++;

            // Insert the word count into the frequency table.
            insertWordCount(freq, wc);

            // Get the next token.
            token = strtok(NULL, " \t\n");
        }
    }

    // Close the text file.
    fclose(fp);

    // Sort the frequency table by word count.
    qsort(freq->words, freq->count, sizeof(WordCount *), compareWordCounts);

    // Print the word counts and their frequencies.
    printWordCounts(freq);

    // Destroy the frequency table and word counts.
    destroyFrequency(freq);

    return EXIT_SUCCESS;
}

// Function to create a new word count.
WordCount *createWordCount(char *word) {
    WordCount *wc = malloc(sizeof(WordCount));
    if (wc == NULL) {
        return NULL;
    }
    wc->word = strdup(word);
    if (wc->word == NULL) {
        free(wc);
        return NULL;
    }
    wc->count = 0;
    return wc;
}

// Function to destroy a word count.
void destroyWordCount(WordCount *wc) {
    free(wc->word);
    free(wc);
}

// Function to create a new frequency.
Frequency *createFrequency(int count) {
    Frequency *freq = malloc(sizeof(Frequency));
    if (freq == NULL) {
        return NULL;
    }
    freq->count = count;
    freq->words = malloc(sizeof(WordCount *) * count);
    if (freq->words == NULL) {
        free(freq);
        return NULL;
    }
    return freq;
}

// Function to destroy a frequency.
void destroyFrequency(Frequency *freq) {
    for (int i = 0; i < freq->count; i++) {
        destroyWordCount(freq->words[i]);
    }
    free(freq->words);
    free(freq);
}

// Function to insert a word count into a frequency.
void insertWordCount(Frequency *freq, WordCount *wc) {
    if (freq->count == 0) {
        freq->words[0] = wc;
        freq->count = 1;
        return;
    }

    int i;
    for (i = 0; i < freq->count; i++) {
        if (strcmp(freq->words[i]->word, wc->word) == 0) {
            break;
        }
    }

    if (i == freq->count) {
        // The word is not in the frequency table.
        freq->words = realloc(freq->words, sizeof(WordCount *) * (freq->count + 1));
        if (freq->words == NULL) {
            fprintf(stderr, "Error: out of memory\n");
            destroyFrequency(freq);
            destroyWordCount(wc);
            return;
        }
        freq->words[freq->count] = wc;
        freq->count++;
        return;
    }

    // The word is already in the frequency table.
    freq->words[i]->count++;
}

// Function to compare two word counts.
int compareWordCounts(const void *a, const void *b) {
    const WordCount *wc1 = *(const WordCount **)a;
    const WordCount *wc2 = *(const WordCount **)b;
    return wc2->count - wc1->count;
}

// Function to print the word counts and their frequencies.
void printWordCounts(Frequency *freq) {
    for (int i = 0; i < freq->count; i++) {
        printf("%s: %d\n", freq->words[i]->word, freq->words[i]->count);
    }
}