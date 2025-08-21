//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

void sanitize_input(char *input) {
    char temp[MAX_INPUT_LENGTH];
    int j = 0;
    
    // Iterate over each character in the input
    for (int i = 0; input[i] != '\0' && i < MAX_INPUT_LENGTH; i++) {
        // Check if the character is alphanumeric or a space
        if (isalnum(input[i]) || isspace(input[i])) {
            temp[j++] = input[i];
        }
    }
    
    // Null terminate the sanitized string
    temp[j] = '\0';
    
    // Copy the sanitized string back to the input
    strncpy(input, temp, MAX_INPUT_LENGTH);
}

void detective_interrogation() {
    char user_input[MAX_INPUT_LENGTH];
    printf("Holmes: My dear Watson, we need to probe the criminal's mind. What do you see?\n");
    printf("Please enter your observations: ");
    
    // Capture the user input
    if (fgets(user_input, sizeof(user_input), stdin) != NULL) {
        // Remove newline character from fgets
        user_input[strcspn(user_input, "\n")] = 0;

        // Sanitize the user input
        sanitize_input(user_input);

        printf("Sanitized Observations: '%s'\n", user_input);
    } else {
        printf("Holmes: Alas! I could not comprehend your rambling.\n");
    }
}

void analyze_clue(char *clue) {
    if (strlen(clue) == 0) {
        printf("Holmes: The clue appears to be utterly devoid of merit.\n");
        return;
    }

    printf("Holmes: Hmm, this clue bears examination. Let's see...\n");

    // Determine the character count of the clue
    int char_count[256] = {0};
    
    for (int i = 0; clue[i] != '\0'; i++) {
        char_count[(unsigned char) clue[i]]++;
    }

    printf("Character Frequency Analysis:\n");
    for (int i = 0; i < 256; i++) {
        if (char_count[i] > 0) {
            printf("'%c' : %d time(s)\n", i, char_count[i]);
        }
    }
}

int main() {
    printf("Welcome to the Sherlock Holmes User Input Sanitizer!\n");
    printf("=====================================\n");

    // Start the detective adventure
    detective_interrogation();
    
    // Ask for a clue after sanitization
    char clue[MAX_INPUT_LENGTH];
    printf("Holmes: Now, let us investigate a potential clue. What have you found?\n");
    printf("Enter your clue: ");
    
    if (fgets(clue, sizeof(clue), stdin) != NULL) {
        // Remove newline character from fgets
        clue[strcspn(clue, "\n")] = 0;

        // Sanitize the clue input
        sanitize_input(clue);
        
        // Analyze the clue
        analyze_clue(clue);
    } else {
        printf("Holmes: It seems you've left me in the dark with nothing but silence.\n");
    }
    
    printf("Holmes: The game is afoot! Until our next inquiry, my dear Watson.\n");
    return 0;
}