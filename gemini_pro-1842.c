//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store a word and its frequency
typedef struct {
    char *word;
    int count;
} word_freq;

// Function to compare two word_freq structures by their word
int compare_word_freq(const void *a, const void *b) {
    const word_freq *wa = (const word_freq *)a;
    const word_freq *wb = (const word_freq *)b;
    return strcmp(wa->word, wb->word);
}

// Function to count the frequency of words in a text file
void count_word_freq(const char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Split the line into words
        char *words[1024];
        int num_words = 0;
        char *word = strtok(line, " ");
        while (word != NULL) {
            words[num_words++] = word;
            word = strtok(NULL, " ");
        }

        // Count the frequency of each word
        word_freq word_freq[1024];
        int num_word_freq = 0;
        for (int i = 0; i < num_words; i++) {
            int found = 0;
            for (int j = 0; j < num_word_freq; j++) {
                if (strcmp(words[i], word_freq[j].word) == 0) {
                    word_freq[j].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                word_freq[num_word_freq].word = words[i];
                word_freq[num_word_freq].count = 1;
                num_word_freq++;
            }
        }

        // Sort the word_freq structures by their word
        qsort(word_freq, num_word_freq, sizeof(word_freq[0]), compare_word_freq);

        // Print the word_freq structures
        for (int i = 0; i < num_word_freq; i++) {
            printf("%s: %d\n", word_freq[i].word, word_freq[i].count);
        }
    }

    // Close the file
    fclose(file);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    count_word_freq(argv[1]);

    return 0;
}