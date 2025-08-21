//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MAX_ATTEMPTS 5

// Global variables
int attempts = 0;
char input[MAX_LENGTH];
char expected[MAX_LENGTH];

// Function to get input from user
void get_input() {
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
}

// Function to check if input is correct
int check_input() {
    if (strcmp(input, expected) == 0) {
        return 1;
    } else {
        return 0;
    }
}

// Function to display error message
void display_error() {
    printf("Oops! That's not correct. Try again\n");
}

int main() {
    // Initialize variables
    attempts = 0;

    // Loop until correct input is entered
    while (1) {
        // Get input from user
        get_input();

        // Check if input is correct
        if (check_input()) {
            break;
        }

        // Increment attempts
        attempts++;

        // Display error message if too many attempts
        if (attempts >= MAX_ATTEMPTS) {
            display_error();
            break;
        }
    }

    // Print success message if correct input is entered
    if (attempts == MAX_ATTEMPTS) {
        printf("You took %d attempts to get it right! Congratulations!\n", attempts);
    }

    return 0;
}