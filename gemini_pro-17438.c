//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to tokenize the input text
char **tokenize(char *text, int *num_tokens) {
    char **tokens = NULL;
    char *token;
    int i = 0;

    // Get the first token
    token = strtok(text, " .,:!?;()\n");

    // Loop through the remaining tokens
    while (token != NULL) {
        // Reallocate the tokens array if necessary
        if (i >= *num_tokens) {
            *num_tokens *= 2;
            tokens = realloc(tokens, *num_tokens * sizeof(char *));
        }

        // Add the token to the array
        tokens[i++] = token;

        // Get the next token
        token = strtok(NULL, " .,:!?;()\n");
    }

    // Return the tokens array
    return tokens;
}

// Function to calculate the frequency of each token
int *calculate_frequencies(char **tokens, int num_tokens) {
    int *frequencies = calloc(num_tokens, sizeof(int));
    int i;

    // Loop through the tokens and count the frequency of each one
    for (i = 0; i < num_tokens; i++) {
        frequencies[i] = 1;
        for (int j = i + 1; j < num_tokens; j++) {
            if (strcmp(tokens[i], tokens[j]) == 0) {
                frequencies[i]++;
                frequencies[j] = 0;
            }
        }
    }

    // Return the frequencies array
    return frequencies;
}

// Function to find the top N most frequent tokens
char **find_top_n_tokens(char **tokens, int num_tokens, int *frequencies, int n) {
    char **top_n_tokens = NULL;
    int i, j;

    // Sort the tokens by frequency
    for (i = 0; i < num_tokens; i++) {
        for (j = i + 1; j < num_tokens; j++) {
            if (frequencies[i] < frequencies[j]) {
                char *temp = tokens[i];
                tokens[i] = tokens[j];
                tokens[j] = temp;

                int temp2 = frequencies[i];
                frequencies[i] = frequencies[j];
                frequencies[j] = temp2;
            }
        }
    }

    // Get the top N tokens
    top_n_tokens = malloc(n * sizeof(char *));
    for (i = 0; i < n; i++) {
        top_n_tokens[i] = tokens[i];
    }

    // Return the top N tokens array
    return top_n_tokens;
}

// Function to generate the summary
char *generate_summary(char **top_n_tokens, int n, char *input_text) {
    char *summary = malloc(1000);
    int i, j;

    // Loop through the input text and replace the top N tokens with their summaries
    for (i = 0; i < n; i++) {
        char *token = top_n_tokens[i];
        char *summary_token = "**SUMMARY**";

        for (j = 0; j < strlen(input_text); j++) {
            if (strncmp(&input_text[j], token, strlen(token)) == 0) {
                strncpy(&input_text[j], summary_token, strlen(summary_token));
            }
        }
    }

    // Copy the input text to the summary
    strcpy(summary, input_text);

    // Return the summary
    return summary;
}

int main() {
    // Get the input text
    char *input_text = "The quick brown fox jumped over the lazy dog. The quick brown fox jumped over the lazy dog. The quick brown fox jumped over the lazy dog.";

    // Tokenize the input text
    int num_tokens = 100;
    char **tokens = tokenize(input_text, &num_tokens);

    // Calculate the frequency of each token
    int *frequencies = calculate_frequencies(tokens, num_tokens);

    // Find the top N most frequent tokens
    int n = 5;
    char **top_n_tokens = find_top_n_tokens(tokens, num_tokens, frequencies, n);

    // Generate the summary
    char *summary = generate_summary(top_n_tokens, n, input_text);

    // Print the summary
    printf("%s", summary);

    // Free the allocated memory
    free(tokens);
    free(frequencies);
    free(top_n_tokens);
    free(summary);

    return 0;
}