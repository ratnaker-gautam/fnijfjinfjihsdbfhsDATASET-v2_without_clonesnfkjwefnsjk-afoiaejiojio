//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Structure to hold word counts
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

// Function prototypes
void init_word_counts(WordCount *word_counts, int *size);
void add_word(WordCount *word_counts, int *size, const char *word);
void print_word_counts(WordCount *word_counts, int size);
void sort_word_counts(WordCount *word_counts, int size);
void free_memory(WordCount *word_counts, int size);

int main(int argc, char *argv[]) {
    // Check if the user provided a filename
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    // Check if the file opened successfully
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    WordCount word_counts[MAX_WORDS];
    int size = 0;
    init_word_counts(word_counts, &size);
    
    char buffer[256];
    // Read words from the file and count their occurrences
    while (fscanf(file, " %255s", buffer) == 1) {
        add_word(word_counts, &size, buffer);
    }

    fclose(file);

    // Sort the word counts
    sort_word_counts(word_counts, size);
    
    // Print the results
    printf("Word Count:\n");
    print_word_counts(word_counts, size);

    // Free allocated memory
    free_memory(word_counts, size);
    return EXIT_SUCCESS;
}

// Initialize the word counts
void init_word_counts(WordCount *word_counts, int *size) {
    *size = 0;
}

// Add a word to the count
void add_word(WordCount *word_counts, int *size, const char *word) {
    // Check if the word already exists
    for (int i = 0; i < *size; i++) {
        if (strcmp(word_counts[i].word, word) == 0) {
            word_counts[i].count++;
            return;
        }
    }

    // If it's a new word, add it to the list
    if (*size < MAX_WORDS) {
        strcpy(word_counts[*size].word, word);
        word_counts[*size].count = 1;
        (*size)++;
    } else {
        fprintf(stderr, "Maximum word limit reached, ignoring new words.\n");
    }
}

// Print the word counts
void print_word_counts(WordCount *word_counts, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

// Sort the word counts in descending order of count
void sort_word_counts(WordCount *word_counts, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (word_counts[i].count < word_counts[j].count) {
                WordCount temp = word_counts[i];
                word_counts[i] = word_counts[j];
                word_counts[j] = temp;
            }
        }
    }
}

// Free allocated memory
void free_memory(WordCount *word_counts, int size) {
    // In this case, we do not have dynamic memory to free,
    // but we could handle additional logic if needed.
    printf("Memory freed, completed words counting.\n");
}