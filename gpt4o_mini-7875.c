//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: shocked
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Move left pointer towards the center
        while (left < right && !isalnum(str[left])) left++;
        // Move right pointer towards the center
        while (left < right && !isalnum(str[right])) right--;

        // Compare characters
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    
    return 1; // It is a palindrome
}

// Function to handle user input and checking
void checkPalindrome() {
    char input[256]; // Buffer for user input
    printf("😱 Oh my goodness! Enter a word or a phrase: ");
    fgets(input, sizeof(input), stdin);

    // Remove newline character if present
    input[strcspn(input, "\n")] = 0; 
    
    // Check if it is a palindrome
    if (isPalindrome(input)) {
        printf("🎉 Woah! It's a palindrome! 😱 '%s' reads the same forwards and backwards! 🎉\n", input);
    } else {
        printf("😢 Aww snap! '%s' is NOT a palindrome... 😢 It's different when read in reverse!\n", input);
    }
}

// Main function
int main() {
    printf("👀 Welcome to the SHOCKING Palindrome Checker! 😱\n");
    while (1) {
        checkPalindrome();
        printf("\n😳 Do you want to check another phrase? (yes/no): ");
        
        char response[10];
        fgets(response, sizeof(response), stdin);
        response[strcspn(response, "\n")] = 0; // Remove newlines

        if (strcasecmp(response, "no") == 0) {
            printf("😢 Oh no! You're leaving already?! But we were just getting started! 😱\n");
            break;
        } else if (strcasecmp(response, "yes") == 0) {
            printf("🤗 Awesome! Let's keep going! 😄\n");
        } else {
            printf("🤨 Hmm, I didn’t understand that. Let's assume you're saying YES! 😅\n");
        }
    }

    printf("🛑 Thank you for joining the SHOCKING Palindrome Checker! Until next time! 🥳\n");
    return 0;
}