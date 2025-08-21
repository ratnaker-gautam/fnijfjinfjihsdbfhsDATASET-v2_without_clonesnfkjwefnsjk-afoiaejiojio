//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STRING_LENGTH 100
#define MAX_ARRAY_SIZE 1000

// Structure to store the search parameters
typedef struct {
    char *word; // Search word
    char *text; // Text to search in
    int start; // Start index of the text
    int end; // End index of the text
} search_params;

// Function to perform the search
int search(search_params *params) {
    int i, j; // Loop indices
    int found = 0; // Flag to indicate if the word was found

    // Initialize the search array
    char search_array[MAX_ARRAY_SIZE];
    for (i = 0; i < MAX_ARRAY_SIZE; i++) {
        search_array[i] = 0;
    }

    // Loop through the text and mark the occurrences of the word
    for (i = params->start; i <= params->end; i++) {
        if (strstr(params->text + i, params->word)) {
            search_array[i - params->start] = 1;
            found = 1;
        }
    }

    // Check if the word was found
    if (found) {
        // Print the index of the first occurrence
        printf("First occurrence found at index %d\n", search_array[0]);
    } else {
        printf("Word not found in the text\n");
    }

    return found;
}

int main() {
    // Initialize the search parameters
    search_params params;
    params.word = "scientific";
    params.text = "The scientific method is a systematic process used to develop and test scientific knowledge";
    params.start = 0;
    params.end = strlen(params.text) - 1;

    // Perform the search
    if (search(&params)) {
        printf("Word found in the text\n");
    } else {
        printf("Word not found in the text\n");
    }

    return 0;
}