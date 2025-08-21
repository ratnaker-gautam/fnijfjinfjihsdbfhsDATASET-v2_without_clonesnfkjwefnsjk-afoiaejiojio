//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_SANITIZED_LENGTH 255

// Function to sanitize the input
void funnySanitizeInput(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0' && j < MAX_SANITIZED_LENGTH; i++) {
        // Allow only alphabets, numbers, and some amusing symbols
        if (isalnum(input[i]) || input[i] == '!' || input[i] == '?' || input[i] == '@' || input[i] == '#') {
            sanitized[j++] = input[i];
        } else {
            // Adding some humor with emoji
            if (input[i] == '<') {
                strcat(sanitized, " 🙅‍♂️ "); // Nope!
            } else if (input[i] == '>') {
                strcat(sanitized, " 👎 "); // Dislike!
            } else {
                sanitized[j++] = '_'; // Replace other bad guys with underscores
            }
        }
    }
    sanitized[j] = '\0'; // Null-terminate the string
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char sanitized[MAX_SANITIZED_LENGTH + 1];

    printf("Welcome to the Funny Input Sanitizer!\n");
    printf("Please type something weird and we will make it all nice and proper (or at least try to)!\n");
    
    printf("> ");
    fgets(input, sizeof(input), stdin);
    
    // Remove the newline character if present
    input[strcspn(input, "\n")] = 0;

    funnySanitizeInput(input, sanitized);

    printf("Input after the sanitization process:\n");
    printf("Your original funky input: \"%s\"\n", input);
    printf("Sanitized input: \"%s\"\n", sanitized);
    
    // Let's add some more humor:
    if (strlen(sanitized) == 0) {
        printf("All your characters were rejected as 'party poopers'.\n");
        printf("Try again, and this time, be nicer! 🌈\n");
    } else {
        printf("Your input is now party-ready! 🎉\n");
        printf("Go show it off to your friends and let the good times roll! 🎈\n");
    }

    // A little quip to end it:
    printf("Remember: Keep your inputs clean... like your room... let's not talk about that, ok? 😜\n");

    return 0;
}