//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 100
#define MAX_WORDS 100

// Function to process text: count words, find unique, and display results
void process_text(char *text) {
    char *words[MAX_WORDS];
    int word_count = 0;

    // Split the text into words
    char *token = strtok(text, " \n\t.,!?;:\"()[]{}-");
    while (token != NULL && word_count < MAX_WORDS) {
        // Allocate memory for the word and store it in the words array
        words[word_count] = (char *)malloc((strlen(token) + 1) * sizeof(char));
        if (words[word_count] == NULL) {
            fprintf(stderr, "Memory allocation failed!\n");
            exit(1);
        }
        strcpy(words[word_count], token);
        word_count++;
        token = strtok(NULL, " \n\t.,!?;:\"()[]{}-");
    }

    // Sort the words to find unique ones
    for (int i = 0; i < word_count - 1; i++) {
        for (int j = i + 1; j < word_count; j++) {
            if (strcmp(words[i], words[j]) > 0) {
                char *temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Display the unique words and their counts
    printf("Unique words and their counts:\n");
    for (int i = 0; i < word_count; i++) {
        if (i == 0 || strcmp(words[i], words[i - 1]) != 0) {
            int count = 1;
            for (int j = i + 1; j < word_count; j++) {
                if (strcmp(words[i], words[j]) == 0) {
                    count++;
                }
            }
            printf("Word: '%s' | Count: %d\n", words[i], count);
        }
    }

    // Free allocated memory for all words
    for (int i = 0; i < word_count; i++) {
        free(words[i]);
    }
}

int main() {
    // Making our program engaging with a curious introduction
    printf("Welcome, dear reader, to the Textual Chronicles!\n");
    printf("This program will unveil the secrets of your text’s words.\n");
    printf("Please enter the text you'd like to analyze (end with EOF, Ctrl+D):\n");

    // Using dynamic memory to hold the input text
    char *input_text = (char *)malloc(MAX_LINE_LENGTH * sizeof(char));
    if (input_text == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return 1;
    }

    // Gather the text input from the user
    size_t total_read = 0;
    while (fgets(input_text + total_read, MAX_LINE_LENGTH, stdin) != NULL) {
        total_read += strlen(input_text + total_read);
        if (total_read >= MAX_LINE_LENGTH) {
            break; // Avoid overflow for huge text
        }
    }

    // Process the gathered text
    process_text(input_text);

    // Free dynamic memory for input text
    free(input_text);
    printf("Thank you for sharing your words; the journey ends here.\n");
    return 0;
}