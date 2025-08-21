//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: active
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LENGTH 20

// Structure to represent the search state
typedef struct {
    char current; // Current character
    char target; // Target character to search
    int index; // Index of the current character in the string
} search_state_t;

// Function to perform the search
search_state_t* search(const char* str, char target) {
    // Initialize the search state
    search_state_t state = {
        .current = *str,
        .target = target,
        .index = 0
    };

    // Search the string
    while (state.index < strlen(str)) {
        // Check if the current character is the target
        if (state.current == target) {
            // Found the target, return the search state
            return &state;
        }

        // Move to the next character
        state.index++;
        state.current = *(str + state.index);

        // Check if we've reached the end of the string
        if (state.index >= strlen(str)) {
            // Not found, return a failure state
            return NULL;
        }
    }

    // Not found, return a failure state
    return NULL;
}

int main() {
    // Test the search function
    char str[] = "Hello World!";
    char target = 'E';
    search_state_t* state = search(str, target);

    // Check if the search was successful
    if (state != NULL) {
        printf("Found %c at index %d\n", state->target, state->index);
    } else {
        printf("Not found\n");
    }

    return 0;
}