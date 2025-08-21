//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 1000

// Function to strip non-alphanumeric characters and convert to lowercase
void preprocessString(char *input, char *processed) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            processed[j++] = tolower(input[i]);
        }
    }
    processed[j] = '\0'; // Null-terminate the processed string
}

// Function to check if a string is a palindrome
int isPalindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

int main() {
    char input[MAX_LEN];
    char processed[MAX_LEN];
    
    printf("🎉 Welcome to the Ultimate Palindrome Checker! 🎉\n");
    printf("Enter a string (or type 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_LEN, stdin);
        
        if (strncmp(input, "exit", 4) == 0) {
            printf("🚪 Exiting... Goodbye!\n");
            break;
        }

        // Remove newline character from the string
        input[strcspn(input, "\n")] = 0;

        preprocessString(input, processed);
        
        printf("You entered: \"%s\"\n", input);
        printf("Processed string for palindrome check: \"%s\"\n", processed);
        
        if (isPalindrome(processed)) {
            printf("🎊 Surprise! The input is a palindrome! 🎊\n");
        } else {
            printf("😱 Oh no! The input is NOT a palindrome! 😱\n");
        }
        
        printf("\n🌈 Let's check another string! 🌈\n");
    }

    return 0;
}