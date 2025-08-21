//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to remove punctuation from a string
char *remove_punctuation(char *str) {
    int len = strlen(str);
    char *new_str = malloc(len + 1);
    int i, j = 0;
    for (i = 0; i < len; i++) {
        if (str[i] != '.' && str[i] != ',' && str[i] != ';' && str[i] != ':') {
            new_str[j++] = str[i];
        }
    }
    new_str[j] = '\0';
    return new_str;
}

// Function to summarize a text
char *summarize(char *text) {
    // Remove punctuation from the text
    char *text_without_punctuation = remove_punctuation(text);

    // Tokenize the text into words
    char *tokens[1000];
    int num_tokens = 0;
    char *token = strtok(text_without_punctuation, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }

    // Count the frequency of each word
    int word_counts[1000];
    memset(word_counts, 0, sizeof(word_counts));
    int i;
    for (i = 0; i < num_tokens; i++) {
        int j;
        for (j = 0; j < num_tokens; j++) {
            if (strcmp(tokens[i], tokens[j]) == 0) {
                word_counts[i]++;
            }
        }
    }

    // Sort the words by frequency
    int sorted_indices[1000];
    memset(sorted_indices, 0, sizeof(sorted_indices));
    for (i = 0; i < num_tokens; i++) {
        int max_index = i;
        int j;
        for (j = i + 1; j < num_tokens; j++) {
            if (word_counts[j] > word_counts[max_index]) {
                max_index = j;
            }
        }
        sorted_indices[i] = max_index;
    }

    // Generate the summary
    char *summary = malloc(1000);
    int len = 0;
    for (i = 0; i < num_tokens && len < 1000; i++) {
        int index = sorted_indices[i];
        len += strlen(tokens[index]) + 1;
        strcat(summary, tokens[index]);
        strcat(summary, " ");
    }
    return summary;
}

int main() {
    char *text = "In a world full of chaos, there was you. You were the calm in my storm, the light in my darkness. Every moment with you was like a dream, a stolen glance, a whispered secret. Your smile could brighten the darkest of days, and your laughter could fill my heart with joy. You were my everything, my soulmate, my destiny. But fate had other plans, and now we're just a memory, a bittersweet reminder of what could have been. But I will always cherish the love we shared, and I will never forget the moments we had together. You will forever hold a piece of my heart, my dearest love.";

    char *summary = summarize(text);
    printf("Original Text:\n%s\n\n", text);
    printf("Summary:\n%s\n", summary);

    return 0;
}