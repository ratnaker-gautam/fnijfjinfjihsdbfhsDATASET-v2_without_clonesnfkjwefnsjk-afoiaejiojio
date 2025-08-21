//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in a file
#define MAX_WORDS 1000

// Define the structure of a word
typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

// Define the function to compare two words
int compare_words(const void *a, const void *b) {
    Word *word1 = (Word *)a;
    Word *word2 = (Word *)b;
    return strcmp(word1->word, word2->word);
}

// Define the main function
int main(int argc, char *argv[]) {
    // Check the number of arguments
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Open the file
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    // Create an array to store the words
    Word words[MAX_WORDS];
    int num_words = 0;

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Remove any punctuation from the word
            int i = 0;
            while (token[i] != '\0') {
                if (ispunct(token[i])) {
                    token[i] = '\0';
                    break;
                }
                i++;
            }

            // Check if the word is already in the array
            int found = 0;
            for (int j = 0; j < num_words; j++) {
                if (strcmp(token, words[j].word) == 0) {
                    words[j].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(file);

    // Sort the array of words
    qsort(words, num_words, sizeof(Word), compare_words);

    // Print the words and their counts
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return EXIT_SUCCESS;
}