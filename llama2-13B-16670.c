//LLAMA2-13B DATASET v1.0 Category: File handling ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PATH 1024
#define MAX_INPUT 1024

int main() {
    // Create a puzzle box
    char puzzle_box[MAX_PATH];
    memset(puzzle_box, 0, MAX_PATH);

    // Create a hidden key
    char hidden_key[MAX_INPUT];
    memset(hidden_key, 0, MAX_INPUT);

    // Generate a random puzzle
    int puzzle_len = 10;
    for (int i = 0; i < puzzle_len; i++) {
        int rand_char = rand() % 26 + 1;
        hidden_key[i] = rand_char;
        puzzle_box[i] = rand_char;
    }

    // Print the puzzle box
    printf("Puzzle Box: %s\n", puzzle_box);

    // Ask the user for the solution
    printf("Enter the solution: ");
    fgets(hidden_key, MAX_INPUT, stdin);

    // Check if the solution is correct
    int correct = 1;
    for (int i = 0; i < puzzle_len; i++) {
        if (hidden_key[i] != puzzle_box[i]) {
            correct = 0;
            break;
        }
    }

    // Print the result
    if (correct) {
        printf("Congratulations! You solved the puzzle!\n");
    } else {
        printf("Oops! The solution was incorrect. Better luck next time!\n");
    }

    return 0;
}