//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Define a futuristic structure to hold our data
struct GalacticString {
    char original[256];  // original string input
    char processed[256]; // processed string for palindrome check
};

// Function to initialize a GalacticString
void initializeGalacticString(struct GalacticString* gs, const char* input) {
    strncpy(gs->original, input, sizeof(gs->original) - 1);
    gs->original[sizeof(gs->original) - 1] = '\0'; // Ensure null termination
}

// Function to process the string: remove non-alphanumeric characters and convert to lower case
void processString(struct GalacticString* gs) {
    int j = 0;
    for (int i = 0; gs->original[i]; i++) {
        if (isalnum(gs->original[i])) { // check if the character is alphanumeric
            gs->processed[j++] = tolower(gs->original[i]); // convert to lower case
        }
    }
    gs->processed[j] = '\0'; // Null-terminate the processed string
}

// Function to check if the processed string is a palindrome
int isPalindrome(struct GalacticString* gs) {
    int len = strlen(gs->processed);
    for (int i = 0; i < len / 2; i++) {
        if (gs->processed[i] != gs->processed[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to execute the palindrome checker
int main() {
    struct GalacticString gs;
    char input[256];

    printf("Welcome to the Galactic Palindrome Checker 3000!\n");
    printf("Please enter your cosmic phrase: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline character from input

    // Initialize and process the GalacticString
    initializeGalacticString(&gs, input);
    processString(&gs);

    // Check for palindrome status
    if (isPalindrome(&gs)) {
        printf("Amazing! Your phrase '%s' is a palindrome in the galaxy.\n", gs.original);
    } else {
        printf("Alas! Your phrase '%s' is not a palindrome. Keep searching for those cosmic patterns!\n", gs.original);
    }

    printf("Processed string for verification: '%s'\n", gs.processed);
    return 0;
}