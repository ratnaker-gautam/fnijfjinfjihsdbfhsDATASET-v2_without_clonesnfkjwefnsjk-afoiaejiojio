//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: rigorous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to remove stop words from a string
char *remove_stop_words(char *str) {
    char *stop_words[] = {"a", "an", "the", "and", "or", "but", "for", "nor", "so", "yet"};
    int num_stop_words = sizeof(stop_words) / sizeof(char *);

    char *new_str = (char *)malloc(strlen(str) + 1);
    int new_str_idx = 0;

    for (int i = 0; i < strlen(str); i++) {
        int is_stop_word = 0;
        for (int j = 0; j < num_stop_words; j++) {
            if (strcmp(str + i, stop_words[j]) == 0) {
                is_stop_word = 1;
                break;
            }
        }
        if (!is_stop_word) {
            new_str[new_str_idx] = str[i];
            new_str_idx++;
        }
    }
    new_str[new_str_idx] = '\0';

    return new_str;
}

// Function to tokenize a string into an array of words
char **tokenize_string(char *str) {
    char **tokens = (char **)malloc(sizeof(char *) * 1024);
    int num_tokens = 0;

    char *token = strtok(str, " ");
    while (token != NULL) {
        tokens[num_tokens] = token;
        num_tokens++;
        token = strtok(NULL, " ");
    }

    return tokens;
}

// Function to calculate the frequency of each word in a string
int *calculate_word_frequencies(char **tokens, int num_tokens) {
    int *frequencies = (int *)malloc(sizeof(int) * num_tokens);

    for (int i = 0; i < num_tokens; i++) {
        frequencies[i] = 0;
        for (int j = 0; j < num_tokens; j++) {
            if (strcmp(tokens[i], tokens[j]) == 0) {
                frequencies[i]++;
            }
        }
    }

    return frequencies;
}

// Function to sort the words in a string by frequency
char **sort_words_by_frequency(char **tokens, int *frequencies, int num_tokens) {
    for (int i = 0; i < num_tokens; i++) {
        for (int j = i + 1; j < num_tokens; j++) {
            if (frequencies[i] < frequencies[j]) {
                char *temp_token = tokens[i];
                tokens[i] = tokens[j];
                tokens[j] = temp_token;

                int temp_frequency = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp_frequency;
            }
        }
    }

    return tokens;
}

// Function to generate a summary of a string
char *summarize_string(char *str, int num_sentences) {
    char *new_str = (char *)malloc(strlen(str) + 1);
    int new_str_idx = 0;

    // Remove stop words from the string
    char *stop_words_removed = remove_stop_words(str);

    // Tokenize the string into an array of words
    char **tokens = tokenize_string(stop_words_removed);

    // Calculate the frequency of each word in the string
    int *frequencies = calculate_word_frequencies(tokens, sizeof(tokens) / sizeof(char *));

    // Sort the words in the string by frequency
    char **sorted_tokens = sort_words_by_frequency(tokens, frequencies, sizeof(tokens) / sizeof(char *));

    // Generate a summary of the string
    for (int i = 0; i < num_sentences; i++) {
        new_str[new_str_idx] = sorted_tokens[i];
        new_str_idx++;
        new_str[new_str_idx] = ' ';
        new_str_idx++;
    }
    new_str[new_str_idx] = '\0';

    return new_str;
}

int main() {
    char *str = "The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog. The quick brown fox jumps over the lazy dog.";
    int num_sentences = 2;

    // Summarize the string
    char *summary = summarize_string(str, num_sentences);

    // Print the summary
    printf("%s\n", summary);

    return 0;
}