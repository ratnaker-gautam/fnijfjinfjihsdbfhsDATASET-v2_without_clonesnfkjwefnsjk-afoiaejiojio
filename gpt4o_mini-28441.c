//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// A fantastical function to clean up the input
void sanitize_input(const char *input, char *sanitized) {
    int i = 0, j = 0;
    // Have a jolly time cleaning the input
    while (input[i] != '\0') {
        // Check if the input character is an alphanumeric character
        if (isalnum((unsigned char)input[i])) {
            sanitized[j++] = input[i];
        } else if (isspace((unsigned char)input[i])) {
            // Allow spaces for good measure, phew!
            sanitized[j++] = ' ';
        }
        // Skip over any other mischievous characters
        i++;
    }
    sanitized[j] = '\0'; // Null-terminate the sanitized string
}

// A whimsical function to display the result
void display_sanitized(const char *sanitized) {
    printf("Behold, the sanitized input is: \"%s\"\n", sanitized);
}

// An enchanting main function to spark joy
int main() {
    // Prepare for a grand adventure!
    char input[256];
    char sanitized[256];

    printf("Welcome, brave user! Please enter your wildest thoughts (up to 255 characters):\n");

    // Gather input from the adventurous user
    fgets(input, sizeof(input), stdin);
    
    // Escape the treacherous newline character!
    input[strcspn(input, "\n")] = 0;

    // Off we go to sanitize this wild input
    sanitize_input(input, sanitized);

    // Display the magnificent results
    display_sanitized(sanitized);

    // Let the user know the journey is complete!
    printf("Thank you for your input; your words have been safely sanitized!\n");

    return 0; // Return victorious!
}