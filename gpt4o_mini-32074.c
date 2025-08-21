//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORDS 1000

// Structure to hold word frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFreq;

// Function to convert string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to split a string into words
int split_into_words(const char *str, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char *token;
    char *temp_str = strdup(str); // Duplicate the string to avoid modifying the original one

    token = strtok(temp_str, " \n"); // Split by space and newline
    while (token != NULL && count < MAX_WORDS) {
        to_lowercase(token); // Convert to lowercase
        strncpy(words[count], token, MAX_WORD_LENGTH - 1);
        words[count][MAX_WORD_LENGTH - 1] = '\0'; // Null terminate
        count++;
        token = strtok(NULL, " \n");
    }
    free(temp_str); // Free the duplicated string
    return count;
}

// Function to add or update word frequency in the array
void add_word(WordFreq *word_freqs, int *size, const char *word) {
    for (int i = 0; i < *size; i++) {
        if (strcmp(word_freqs[i].word, word) == 0) {
            word_freqs[i].count++;
            return;
        }
    }
    
    // If not found, add a new word
    strncpy(word_freqs[*size].word, word, MAX_WORD_LENGTH - 1);
    word_freqs[*size].word[MAX_WORD_LENGTH - 1] = '\0'; // Null terminate
    word_freqs[*size].count = 1;
    (*size)++;
}

// Function to sort word frequencies in descending order
int compare(const void *a, const void *b) {
    WordFreq *wf1 = (WordFreq *)a;
    WordFreq *wf2 = (WordFreq *)b;
    return wf2->count - wf1->count; // Descending order
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    WordFreq word_freqs[MAX_WORDS];
    int word_count = 0;
    
    while (fgets(line, sizeof(line), file)) {
        int count = split_into_words(line, words);
        for (int i = 0; i < count; i++) {
            add_word(word_freqs, &word_count, words[i]);
        }
    }

    fclose(file);
    
    // Sort the word frequencies
    qsort(word_freqs, word_count, sizeof(WordFreq), compare);

    // Print the word frequencies
    printf("Word Frequencies:\n");
    for (int i = 0; i < word_count; i++) {
        printf("%s: %d\n", word_freqs[i].word, word_freqs[i].count);
    }

    return 0;
}