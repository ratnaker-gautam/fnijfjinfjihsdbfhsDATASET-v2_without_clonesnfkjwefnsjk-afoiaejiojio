//LLAMA2-13B DATASET v1.0 Category: Word Count Tool ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORD_COUNT 100
#define MIN_WORD_LEN 3

// Structure to store word count data
typedef struct {
    int word_count[26];  // Array to store word count for each letter of the alphabet
    int total_words;     // Total number of words in the input string
} word_count_t;

// Function to calculate word count
void word_count(char *input_str, word_count_t *word_count_data) {
    int i, j, word_len;
    char word[26];  // Array to store individual words

    // Initialize word count data
    for (i = 0; i < 26; i++) {
        word_count_data->word_count[i] = 0;
    }

    // Split input string into individual words
    char *token = strtok(input_str, " ");
    while (token != NULL) {
        // Skip empty strings
        if (*token == '\0') {
            continue;
        }

        // Store word in word array
        word[0] = *token;
        for (j = 1; j < strcspn(token, " "); j++) {
            word[j] = *(token + j);
        }

        // Increment word count for current word
        word_count_data->word_count[word[0] - 'a']++;

        // Move to next word
        token = strtok(NULL, " ");
    }

    // Calculate total number of words
    word_count_data->total_words = strcspn(input_str, " ");
}

int main() {
    // Declare input string
    char input_str[100];
    printf("Enter a sentence or phrase: ");
    fgets(input_str, 100, stdin);

    // Declare word count data
    word_count_t word_count_data;

    // Calculate word count
    word_count(input_str, &word_count_data);

    // Print word count data
    printf("Word Count:\n");
    for (int i = 0; i < 26; i++) {
        printf("%c: %d\n", i + 'a', word_count_data.word_count[i]);
    }
    printf("Total Words: %d\n", word_count_data.total_words);

    return 0;
}