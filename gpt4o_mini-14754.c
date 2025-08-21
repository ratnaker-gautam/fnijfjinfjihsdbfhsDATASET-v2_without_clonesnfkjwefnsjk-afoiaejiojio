//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: puzzling
#include <stdio.h>
#include <string.h>

// Function to swap characters at positions i and j
void swap(char *x, char *y) {
    char temp;
    temp = *x;
    *x = *y;
    *y = temp;
}

// Recursive function to generate permutations
void permute(char *str, int left, int right) {
    // If left index equals right, we have a permutation!
    if (left == right) {
        printf("%s\n", str); // Display the permutation
    } else {
        // Loop through each character position
        for (int i = left; i <= right; i++) {
            // Swap the current character with the leftmost character
            swap((str + left), (str + i));

            // Recursively generate permutations for the remaining characters
            permute(str, left + 1, right);

            // Backtrack: restore the original string
            swap((str + left), (str + i));
        }
    }
}

// Main function: The entrance of our puzzling labyrinth
int main() {
    char str[100];

    // Introductory message to set the stage
    printf("Welcome to the Permutation Puzzle!\n");
    printf("Enter a string to unveil its enigmatic permutations: ");
    
    // Read the string from user
    fgets(str, sizeof(str), stdin);
    
    // Remove the newline character introduced by fgets
    str[strcspn(str, "\n")] = 0;

    // Calculate the length of the input string
    int n = strlen(str);

    // Begin the recursive journey into the world of permutations
    printf("\nThe permutations of the string \"%s\" are:\n", str);
    permute(str, 0, n - 1);

    // Concluding message as our journey ends
    printf("\nThank you for exploring the depths of recursion with us!\n");
    
    return 0;
}