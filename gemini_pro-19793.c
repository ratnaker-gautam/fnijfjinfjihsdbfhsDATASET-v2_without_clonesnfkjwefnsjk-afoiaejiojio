//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to summarize a string
char *summarize(char *str, int len) {
    // Check for invalid input
    if (str == NULL || len <= 0) {
        return NULL;
    }

    // Remove leading and trailing spaces
    while (isspace(*str)) {
        str++;
        len--;
    }
    while (isspace(str[len - 1])) {
        len--;
    }

    // If the string is empty, return an empty string
    if (len == 0) {
        return strdup("");
    }

    // Find the first sentence
    char *sentence = str;
    while (*sentence && *sentence != '.') {
        sentence++;
    }

    // If there is no sentence, return the whole string
    if (*sentence == '\0') {
        return strdup(str);
    }

    // Summarize the sentence
    char *summary = summarize(str, sentence - str);

    // Return the summary
    return summary;
}

// Main function
int main() {
    // Get the input string
    char *str = "This is a test string. This is a sentence. This is another sentence.";

    // Summarize the string
    char *summary = summarize(str, strlen(str));

    // Print the summary
    printf("%s\n", summary);

    // Free the memory allocated for the summary
    free(summary);

    return 0;
}