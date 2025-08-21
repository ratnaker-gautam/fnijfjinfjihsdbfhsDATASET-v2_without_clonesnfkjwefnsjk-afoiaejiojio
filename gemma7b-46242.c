//Gemma-7B DATASET v1.0 Category: Text Summarizer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

int main() {
    char buffer[MAX_BUFFER_SIZE] = "";
    char text[MAX_BUFFER_SIZE] = "";
    int text_length = 0;

    // Get the text from the user
    printf("Enter text: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Remove the newline character from the end of the text
    text_length = remove_newline(buffer, text);

    // Summarize the text
    summarize_text(text, text_length);

    // Print the summary
    printf("Summary: \n");
    printf("%s\n", text);

    return 0;
}

int remove_newline(char *text, char *dest) {
    int i = 0, j = 0;

    while (text[i] != '\0') {
        if (text[i] != '\n') {
            dest[j] = text[i];
            j++;
        }
        i++;
    }

    dest[j] = '\0';

    return j;
}

void summarize_text(char *text, int text_length) {
    int i = 0, j = 0, summary_length = 0;
    char summary[MAX_BUFFER_SIZE] = "";

    // Calculate the summary length
    summary_length = calculate_summary_length(text, text_length);

    // Summarize the text
    while (i < text_length && j < summary_length) {
        if (text[i] != '\n') {
            summary[j] = text[i];
            j++;
        }
        i++;
    }

    summary[j] = '\0';

    // Copy the summary to the text
    strcpy(text, summary);
}

int calculate_summary_length(char *text, int text_length) {
    int i = 0, summary_length = 0;

    while (i < text_length) {
        if (text[i] != '\n') {
            summary_length++;
        }
        i++;
    }

    return summary_length;
}