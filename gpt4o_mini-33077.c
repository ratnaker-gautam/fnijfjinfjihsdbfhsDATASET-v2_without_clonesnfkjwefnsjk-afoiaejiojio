//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to remove spaces and convert to lowercase
void preprocess(char *str) {
    char temp[100];
    int j = 0;

    for (int i = 0; str[i]; i++) {
        if (isalpha(str[i])) { // Only keep alphabetic characters
            temp[j++] = tolower(str[i]);
        }
    }
    temp[j] = '\0'; // Null terminate the cleaned string
    strcpy(str, temp); // Copy cleaned string back
}

// Function to check if given string is a palindrome
int is_palindrome(char *str) {
    // Quick check for non-empty string
    if (strlen(str) == 0) return 1; // An empty string is a palindrome (that's the spirit!)

    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        if (str[left] != str[right]) {
            printf("Oops! '%c' on the left disagrees with '%c' on the right!\n",
                   str[left], str[right]);
            return 0; // Not a palindrome, go cry in a corner
        }
        left++; // Move to the right
        right--; // Move to the left
    }
    return 1; // It’s a palindrome! Cue the confetti!
}

// Main function - the grand stage for the palindrome drama
int main() {
    char str[100];
    printf("Welcome to the Palindrome Checker 3000!\n");
    printf("Enter a word or phrase to check if it's a palindrome: ");
    
    fgets(str, sizeof(str), stdin); // Gets input from the user
    str[strcspn(str, "\n")] = 0; // Remove the newline character before processing
    
    preprocess(str); // Prepare the string for palindrome checks

    printf("Your processed input (with spaces and cases removed): \"%s\"\n", str);
    
    if (is_palindrome(str)) {
        printf("Yay! \"%s\" is a palindrome 🎉! Your brain deserves a cookie!\n", str);
    } else {
        printf("Oh no! \"%s\" is not a palindrome. Time to rethink your life choices!\n", str);
    }

    // Ending the program with some totally legit wisdom
    printf("Remember, life is like a palindrome: it should read the same forwards and backwards!\n");
    printf("Now go out there and spread your newfound palindrome wisdom!\n");

    return 0; // Indicating that we've dispensed all our wisdom without errors!
}