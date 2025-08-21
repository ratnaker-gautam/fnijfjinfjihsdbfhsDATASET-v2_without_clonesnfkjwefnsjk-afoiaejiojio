//LLAMA2-13B DATASET v1.0 Category: Compression algorithms ; Style: recursive
#include <stdio.h>
#include <string.h>

// Structure to hold the compression state
typedef struct {
    char current; // Current character being processed
    int count; // Number of times current character has been seen
    int last; // Last character seen
} state_t;

// Recursive compression function
void compress(char *input, int *output, int length, state_t *state) {
    // Base case: if the input string is empty, return
    if (length == 0) {
        return;
    }

    // Get the current character and increment the count
    state->current = input[0];
    state->count++;

    // Check if the current character has been seen before
    if (state->last != state->current) {
        // If it hasn't been seen before, set the last character and count to 1
        state->last = state->current;
        state->count = 1;
    }

    // Compress the remaining characters in the input string
    compress(input + 1, output + 1, length - 1, state);

    // If the current character has been seen before, replace it with a reference
    if (state->count > 1) {
        output[0] = state->last;
        output[1] = state->count;
    } else {
        output[0] = state->current;
    }
}

// Main function to compress and print the input string
int main() {
    char input[] = "aaabaaaac";
    int output[sizeof(input) / sizeof(input[0])];
    int length = sizeof(input) / sizeof(input[0]);
    state_t state;

    // Initialize the compression state
    state.current = 0;
    state.count = 0;
    state.last = 0;

    // Compress the input string
    compress(input, output, length, &state);

    // Print the compressed output
    printf("Compressed string: ");
    for (int i = 0; i < length; i++) {
        printf("%c%d", output[i], state.count);
    }
    printf("\n");

    return 0;
}