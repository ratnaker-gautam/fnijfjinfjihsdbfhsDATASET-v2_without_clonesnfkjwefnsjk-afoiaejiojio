//Code Llama-13B DATASET v1.0 Category: Word Count Tool ; Style: accurate
/*
 * Unique C Word Count Tool
 *
 * This program takes a text file as input and counts the number of unique words in the file.
 * It then outputs the number of unique words and the list of unique words.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a word and its frequency
typedef struct {
    char *word;
    int freq;
} Word;

// Function to compare two words
int compare_words(const void *a, const void *b) {
    const Word *word1 = (const Word *) a;
    const Word *word2 = (const Word *) b;
    return strcmp(word1->word, word2->word);
}

// Function to count the number of unique words in a file
int count_unique_words(const char *filename) {
    // Open the file and read its contents
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Unable to open file '%s'\n", filename);
        return -1;
    }

    // Create an array to store the words
    Word words[100];
    int word_count = 0;

    // Read the file line by line
    char line[100];
    while (fgets(line, 100, file) != NULL) {
        // Split the line into words
        char *word = strtok(line, " \n");
        while (word != NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < word_count; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    found = 1;
                    words[i].freq++;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                words[word_count].word = word;
                words[word_count].freq = 1;
                word_count++;
            }

            // Get the next word
            word = strtok(NULL, " \n");
        }
    }

    // Close the file
    fclose(file);

    // Sort the array by word
    qsort(words, word_count, sizeof(Word), compare_words);

    // Print the number of unique words and the list of unique words
    printf("Number of unique words: %d\n", word_count);
    for (int i = 0; i < word_count; i++) {
        printf("%s (%d)\n", words[i].word, words[i].freq);
    }

    return 0;
}

// Driver code
int main(int argc, char *argv[]) {
    // Check if the user has passed a file name
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    // Count the number of unique words in the file
    int result = count_unique_words(argv[1]);

    // Return the result
    return result;
}