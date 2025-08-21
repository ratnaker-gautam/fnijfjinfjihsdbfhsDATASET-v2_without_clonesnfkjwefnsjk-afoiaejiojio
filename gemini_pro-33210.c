//GEMINI-pro DATASET v1.0 Category: Word Frequency Counter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_LENGTH 100

typedef struct {
    char word[MAX_LENGTH];
    int count;
} Word;

int compare_words(const void *a, const void *b) {
    return strcmp(((Word *)a)->word, ((Word *)b)->word);
}

int main() {
    FILE *fp;
    char line[MAX_LENGTH];
    char *token;
    int i, j, k;
    int num_words = 0;
    Word words[MAX_WORDS];
    int counts[MAX_WORDS];

    // Open the input file
    if ((fp = fopen("input.txt", "r")) == NULL) {
        fprintf(stderr, "Error: could not open file input.txt\n");
        return EXIT_FAILURE;
    }

    // Read the input file line by line
    while (fgets(line, MAX_LENGTH, fp) != NULL) {
        // Tokenize the line into words
        token = strtok(line, " ");
        while (token != NULL) {
            // Convert the word to lowercase
            for (i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check if the word is already in the list
            for (j = 0; j < num_words; j++) {
                if (strcmp(words[j].word, token) == 0) {
                    words[j].count++;
                    break;
                }
            }

            // If the word is not in the list, add it
            if (j == num_words) {
                strcpy(words[num_words].word, token);
                words[num_words].count = 1;
                num_words++;
            }

            // Get the next token
            token = strtok(NULL, " ");
        }
    }

    // Close the input file
    fclose(fp);

    // Sort the list of words by frequency
    qsort(words, num_words, sizeof(Word), compare_words);

    // Print the list of words and their frequencies
    for (k = 0; k < num_words; k++) {
        printf("%s: %d\n", words[k].word, words[k].count);
    }

    return EXIT_SUCCESS;
}