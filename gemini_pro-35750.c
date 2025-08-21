//GEMINI-pro DATASET v1.0 Category: Word Count Tool ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the max number of words to count
#define MAX_WORDS 1000

// Define the data structure to store the word and its count
typedef struct {
    char *word;
    int count;
} word_count_t;

// Function to compare two word_count_t structures
int compare_word_count(const void *a, const void *b) {
    const word_count_t *wa = (const word_count_t *)a;
    const word_count_t *wb = (const word_count_t *)b;
    return strcmp(wa->word, wb->word);
}

// Function to count the words in a string
int count_words(const char *string, word_count_t *words) {
    int num_words = 0;
    char *word = strtok((char *)string, " ");
    while (word != NULL) {
        if (num_words >= MAX_WORDS) {
            printf("Error: Too many words in string.\n");
            return -1;
        }
        words[num_words].word = strdup(word);
        words[num_words].count = 1;
        num_words++;
        word = strtok(NULL, " ");
    }
    return num_words;
}

// Function to print the word count
void print_word_count(const word_count_t *words, int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    // Get the input string from the user
    char string[1024];
    printf("Enter a string: ");
    fgets(string, sizeof(string), stdin);

    // Count the words in the string
    word_count_t words[MAX_WORDS];
    int num_words = count_words(string, words);
    if (num_words == -1) {
        return 1;
    }

    // Sort the words by count
    qsort(words, num_words, sizeof(word_count_t), compare_word_count);

    // Print the word count
    print_word_count(words, num_words);

    // Free the memory allocated for the words
    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }

    return 0;
}