//GEMINI-pro DATASET v1.0 Category: Text Summarizer ; Style: artistic
#include <stdio.h>
#include <string.h>

// Initializes the text and the summarized text
char *text, *summary;

// Calculates the length of the summary
int summary_length(char *text) {
    return strlen(text) / 3;
}

// Initializes the summary to a certain length
void init_summary(char *text) {
    int length = summary_length(text);
    summary = (char *)malloc(length);
}

// Fills the summary with the first n words of the text
void fill_summary(char *text) {
    int i = 0;
    char *word;
    while ((word = strtok(text, " ")) != NULL && i < summary_length(text)) {
        strcat(summary, word);
        strcat(summary, " ");
        i++;
    }
}

// Prints the summary
void print_summary(char *summary) {
    printf("%s", summary);
}

int main() {
    // Initializes the text
    text = "This is a text that will be summarized";

    // Initializes the summary
    init_summary(text);

    // Fills the summary
    fill_summary(text);

    // Prints the summary
    print_summary(summary);

    // Frees the allocated memory
    free(summary);

    return 0;
}