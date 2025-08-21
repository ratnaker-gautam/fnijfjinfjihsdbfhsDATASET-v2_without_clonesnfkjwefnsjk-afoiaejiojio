//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the maximum length of a word
#define MAX_WORD_LENGTH 100

// Define the maximum number of words in a file
#define MAX_WORDS 10000

// Define the structure of a word
typedef struct word {
    char *word;
    int count;
} word;

// Function to compare two words
int compare_words(const void *a, const void *b) {
    const word *word1 = (const word *)a;
    const word *word2 = (const word *)b;
    return strcmp(word1->word, word2->word);
}

// Function to count the number of words in a file
int count_words(const char *filename, word *words) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    // Read the file line by line
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL) {
            // Convert the token to lowercase
            char *lowercase_token = strdup(token);
            for (int i = 0; lowercase_token[i] != '\0'; i++) {
                lowercase_token[i] = tolower(lowercase_token[i]);
            }

            // Check if the word is already in the list
            int found = 0;
            for (int i = 0; i < MAX_WORDS; i++) {
                if (strcmp(words[i].word, lowercase_token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the list, add it
            if (!found) {
                int index = 0;
                while (words[index].word != NULL && index < MAX_WORDS) {
                    index++;
                }
                if (index < MAX_WORDS) {
                    words[index].word = lowercase_token;
                    words[index].count = 1;
                }
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the file
    fclose(file);

    return 0;
}

// Function to print the word counts
void print_word_counts(const word *words) {
    // Sort the words by count
    qsort(words, MAX_WORDS, sizeof(word), compare_words);

    // Print the word counts
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word != NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

// Main function
int main() {
    // Create an array of words
    word words[MAX_WORDS];
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    // Count the number of words in the file
    int word_count = count_words("input.txt", words);
    if (word_count == -1) {
        return 1;
    }

    // Print the word counts
    print_word_counts(words);

    return 0;
}