//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_ARRAY_SIZE 100

// Structure to hold the search parameters
typedef struct {
    char *word;
    int start_index;
    int end_index;
} search_params;

// Function to perform a surprise search
int surprise_search(char *array, int size, search_params params) {
    int i, j, k;
    char temp;

    // Shuffle the array
    for (i = 0; i < size; i++) {
        j = rand() % size;
        temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }

    // Search the shuffled array
    for (i = 0; i < size; i++) {
        if (strstr(array + i, params.word) != NULL) {
            // Found the word!
            params.start_index = i;
            break;
        }
    }

    // If the word was not found, return -1
    if (params.start_index == -1) {
        return -1;
    }

    // Calculate the end index
    params.end_index = params.start_index + strlen(params.word);

    // Return the start and end indices
    return params.start_index + params.end_index;
}

int main() {
    char array[MAX_ARRAY_SIZE] = {0};
    int size = 0;

    // Generate some sample data
    for (int i = 0; i < 10; i++) {
        array[size++] = 'a' + (rand() % 26);
    }

    // Perform a surprise search
    search_params params;
    params.word = "surprise";
    params.start_index = -1;
    params.end_index = -1;
    int result = surprise_search(array, size, params);

    // Print the search result
    if (result != -1) {
        printf("Found %s starting at index %d and ending at index %d\n",
            params.word, params.start_index, params.end_index);
    } else {
        printf("Did not find %s\n", params.word);
    }

    return 0;
}