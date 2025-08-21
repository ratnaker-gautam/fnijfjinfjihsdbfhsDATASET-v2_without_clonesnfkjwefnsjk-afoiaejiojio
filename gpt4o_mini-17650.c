//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1024
#define CYBERPUNK_COLOR "\033[1;34m" // Blue color for text
#define RESET_COLOR "\033[0m"

// Function to convert a string to upper case
void to_uppercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper(str[i]);
    }
}

// Function to reverse a string
void reverse_string(char *str) {
    int n = strlen(str);
    for (int i = 0; i < n / 2; i++) {
        char temp = str[i];
        str[i] = str[n - i - 1];
        str[n - i - 1] = temp;
    }
}

// Function to replace spaces with underscores
void replace_spaces_with_underscores(char *str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] == ' ') {
            str[i] = '_';
        }
    }
}

// Function to simulate a 'Hacker' style input
void hacker_style_input(char *prompt, char *output) {
    printf("%s%s", CYBERPUNK_COLOR, prompt);
    fgets(output, MAX_LENGTH, stdin);
    output[strcspn(output, "\n")] = '\0';  // Remove the trailing newline
    to_uppercase(output);
    replace_spaces_with_underscores(output);
    reverse_string(output);
    printf("%sResult: %s%s\n", RESET_COLOR, output, CYBERPUNK_COLOR);
}

int main() {
    char user_input[MAX_LENGTH];

    // Introduction to the Cyberpunk world
    printf("%sWelcome to the Neon-Lit Algorithms of the Neon District!%s\n", CYBERPUNK_COLOR, RESET_COLOR);
    printf("In this world, your words become code and your code becomes reality.\n");
    printf("Enter your secrets and see them transformed into the digital ether...\n");

    // Get user input
    hacker_style_input("Enter your secret string: ", user_input);

    // Additional transformations
    printf("%sProcessing further...\n", CYBERPUNK_COLOR);
    sleep(1); // Simulated processing time
    printf("%sData Reversed: %s%s\n", RESET_COLOR, user_input, CYBERPUNK_COLOR);

    // Prompt for another input
    printf("%sShall we try another?%s\n", RESET_COLOR, CYBERPUNK_COLOR);
    char choice[MAX_LENGTH];
    hacker_style_input("Type Y to continue or N to exit: ", choice);

    // Exit condition
    if (strcmp(choice, "Y") == 0) {
        printf("%sInitiating sequel...%s\n", CYBERPUNK_COLOR, RESET_COLOR);
        main(); // Recursion to allow another run
    } else {
        printf("%sExiting the Cyber Realm. Remember to stay vigilant...%s\n", CYBERPUNK_COLOR, RESET_COLOR);
        exit(0);
    }

    return 0;
}