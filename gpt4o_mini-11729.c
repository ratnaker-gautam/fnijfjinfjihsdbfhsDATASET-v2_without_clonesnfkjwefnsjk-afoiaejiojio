//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100

void stealthy_transform(char *input, char *output); // Transformation function
int cipher_check(char *word); // Palindrome checker function

int main() {
    char incantation[MAX_LEN]; // User input
    char phantasm[MAX_LEN];    // Transformed input

    printf("Whisper your incantation (Max %d characters):\n", MAX_LEN - 1);
    fgets(incantation, MAX_LEN, stdin);

    stealthy_transform(incantation, phantasm); // Transforming the incantation

    if (cipher_check(phantasm)) {
        printf("The incantation '%s' is a palindrome!\n", incantation);
    } else {
        printf("The incantation '%s' is not a palindrome.\n", incantation);
    }

    return 0;
}

// Function to transform the input string into a simpler form
void stealthy_transform(char *input, char *output) {
    int i = 0, j = 0;
    while (input[i]) {
        if (isalnum(input[i])) { // Check if alphanumeric
            output[j++] = tolower(input[i]); // Convert to lower and store
        }
        i++;
    }
    output[j] = '\0'; // Null-terminate transformed string
}

// Function to check if the transformed string is a palindrome
int cipher_check(char *word) {
    int start = 0; // Start pointer
    int end = strlen(word) - 1; // End pointer

    // Loop to check for palindrome
    while (start < end) {
        if (word[start] != word[end]) {
            return 0; // Not a palindrome
        }
        start++;
        end--;
    }
    return 1; // Is a palindrome
}