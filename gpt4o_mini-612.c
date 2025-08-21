//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// The wasteland has been devastated, and only shadows now linger in the remnants of civilization.
// Amidst the ruins, an old machine awaits a user to test the strength of words.
// It is said that only words that mirror themselves hold the secrets to survival.

// Function to convert a string to lowercase and remove non-alphanumeric characters
void prepareString(char *str, char *cleaned) {
    int j = 0;
    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            cleaned[j++] = tolower(str[i]);
        }
    }
    cleaned[j] = '\0'; // Null-terminate the cleaned string
}

// Function to check if a cleaned string is a palindrome
int isPalindrome(char *cleaned) {
    int len = strlen(cleaned);
    for (int i = 0; i < len / 2; i++) {
        if (cleaned[i] != cleaned[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    char input[256];
    char cleaned[256];

    printf("In the dust of the old world, we seek what is true.\n");
    printf("Enter a word or phrase to see if it stands the test of time (palindrome check):\n");

    while (1) {
        printf("> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("Rogue winds carry your words away...\n");
            break;
        }

        // Remove trailing newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("In silence, we part. Remember what was once.\n");
            break;
        }

        // Prepare string by cleaning it up
        prepareString(input, cleaned);
        
        // Check for palindrome
        if (isPalindrome(cleaned)) {
            printf("The echoes of your words are true: '%s' is a palindrome!\n", input);
        } else {
            printf("Alas! The shadows tell no lies: '%s' is not a palindrome.\n", input);
        }
    }

    printf("End of transmission. The whispers of the past remain in the ashes.\n");
    return 0;
}