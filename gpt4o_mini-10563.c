//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: creative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to strip punctuation and convert to lowercase
void cleanse_string(char *str) {
    char temp[strlen(str) + 1];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalnum(str[i])) {
            temp[j++] = tolower(str[i]);
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

// Function to check if a string is a palindrome
int is_palindrome(const char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0; // Not a palindrome
        }
        start++;
        end--;
    }
    return 1; // Is a palindrome
}

// Function to display the result
void display_result(const char *str, int result) {
    if (result) {
        printf("\"%s\" is a palindrome!\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

// Main function to run the palindrome checker
int main() {
    char input[256];
    printf("Welcome to the Creative C Palindrome Checker!\n");
    printf("Please enter a phrase or word to check if it's a palindrome:\n");

    // Taking user input
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    // Cleanse input
    cleanse_string(input);
    
    // Check for palindrome
    int result = is_palindrome(input);
    
    // Display the result
    display_result(input, result);
    
    // Adding some dramatic flair
    printf("As we ponder the beauty of words...\n");
    printf("Perhaps this isn't just a palindrome, but a reflection of our own journeys...\n");
    printf("In the universe of language, we find our own paths mirrored in the letters we choose...\n");
    printf("Thank you for participating in this whimsical exploration of palindromic potential!\n");
    
    return 0;
}