//MISTRAL-7B DATASET v1.0 Category: Spam Detection System ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1024
#define NUM_KEYWORDS 5

// Define the keywords
char* keywords[NUM_KEYWORDS] = {
    "viagra",
    "free",
    "money",
    "lottery",
    "prize"
};

void print_spam_message(const char* message) {
    printf("\nWARNING: Potential spam detected! Message content:\n%s\n", message);
}

int main() {
    char user_input[MAX_INPUT_SIZE];

    printf("Enter a message: ");
    fgets(user_input, MAX_INPUT_SIZE, stdin);

    int has_spam_word = 0;

    // Tokenize the user input into words
    char* token = strtok(user_input, " ");

    while (token != NULL) {
        int keyword_index;

        // Search for each keyword in the user input
        for (keyword_index = 0; keyword_index < NUM_KEYWORDS; keyword_index++) {
            if (strcmp(token, keywords[keyword_index]) == 0) {
                // If a keyword is found, set the flag and break the loop
                has_spam_word = 1;
                break;
            }
        }

        token = strtok(NULL, " ");
    }

    // Check if any spam words were found
    if (has_spam_word) {
        print_spam_message(user_input);
    } else {
        printf("\nMessage is safe.\n");
    }

    return 0;
}