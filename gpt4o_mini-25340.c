//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: happy
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// Function to remove spaces and convert to lower case for palindrome checking
void clean_input(char *input, char *cleaned) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isspace(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0'; // Null terminate the cleaned string
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

// Main function to execute the palindrome check
int main() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("🎉 Welcome to the Happy Palindrome Checker! 🎉\n");
    printf("Please enter a word or phrase to check if it's a palindrome:\n");

    // Read input from the user
    fgets(input, sizeof(input), stdin);
    
    // Clean the input
    clean_input(input, cleaned);

    // Check for palindrome and display results
    if (is_palindrome(cleaned)) {
        printf("💖 Hooray! \"%s\" is a palindrome! 💖\n", cleaned);
    } else {
        printf("😢 Oh no! \"%s\" is not a palindrome. 😢\n", cleaned);
    }

    // A little bit of humor
    printf("Remember, a palindrome reads the same forwards and backwards!\n");
    printf("For example: 'madam', 'racecar', or 'A man a plan a canal Panama'! 🌟\n");
    
    printf("Thank you for playing with the Happy Palindrome Checker! 🌈\n");
    printf("Would you like to try again? (yes/no)\n");

    // Loop until the user says no
    char response[10];
    while (1) {
        fgets(response, sizeof(response), stdin);
        if (strncasecmp(response, "yes", 3) == 0) {
            printf("Great! Please enter another word or phrase:\n");
            fgets(input, sizeof(input), stdin);
            clean_input(input, cleaned);

            if (is_palindrome(cleaned)) {
                printf("💖 Hooray! \"%s\" is a palindrome! 💖\n", cleaned);
            } else {
                printf("😢 Oh no! \"%s\" is not a palindrome. 😢\n", cleaned);
            }
            printf("Would you like to try again? (yes/no)\n");
        } else if (strncasecmp(response, "no", 2) == 0) {
            printf("🌟 Thank you for using the Happy Palindrome Checker! Goodbye! 🌟\n");
            break;
        } else {
            printf("🤔 I didn't quite catch that. Please respond with 'yes' or 'no'.\n");
        }
    }

    return 0;
}