//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    char text[MAX_BUFFER_SIZE];
    char summary[MAX_BUFFER_SIZE];
    int text_length = 0;
    int summary_length = 0;

    // Get the text from the user
    printf("Enter text: ");
    getline(text, MAX_BUFFER_SIZE, stdin);

    // Calculate the text length
    text_length = strlen(text);

    // Summarize the text
    summarize(text, summary, text_length, summary_length);

    // Print the summary
    printf("Summary: \n");
    printf("%s\n", summary);

    return 0;
}

void summarize(char *text, char *summary, int text_length, int *summary_length) {
    int i = 0;
    int j = 0;
    int summary_size = 0;

    // Allocate memory for the summary
    summary = malloc(MAX_BUFFER_SIZE);

    // Iterate over the text and extract the key words
    for (i = 0; i < text_length; i++) {
        // Check if the character is a letter or a number
        if ((text[i] >= 'a' && text[i] <= 'z') || (text[i] >= 'A' && text[i] <= 'Z') || (text[i] >= '0' && text[i] <= '9')) {
            // Add the character to the summary
            summary[j] = text[i];
            j++;
        }
    }

    // Calculate the summary length
    *summary_length = j;

    // Return the summary
    return;
}