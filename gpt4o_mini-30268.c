//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a string is a palindrome
int isPalindrome(char str[]) {
    int left = 0;
    int right = strlen(str) - 1;

    while (left < right) {
        // Ignore non-alphanumeric characters
        while (left < right && !isalnum(str[left])) {
            left++;
        }
        while (left < right && !isalnum(str[right])) {
            right--;
        }

        // Compare characters
        if (tolower(str[left]) != tolower(str[right])) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }

    return 1; // It is a palindrome
}

// Function to read input from the user
void readInput(char *buffer, int size) {
    printf("Enter a string: ");
    fgets(buffer, size, stdin);

    // Removing newline character if it exists
    buffer[strcspn(buffer, "\n")] = 0;
}

// Function to print result based on palindrome check
void printResult(char str[], int result) {
    if (result) {
        printf("\"%s\" is a palindrome.\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

// Main function to drive the program logic
int main() {
    char input[256]; // Buffer to hold user input

    // Read user input
    readInput(input, sizeof(input));

    // Check if the input string is a palindrome
    int result = isPalindrome(input);

    // Print the result
    printResult(input, result);

    return 0; // End of program
}

// Optional: Function to demonstrate more examples
void checkMoreExamples() {
    char *examples[] = {
        "A man, a plan, a canal: Panama",
        "race a car",
        "No 'x' in Nixon",
        "Was it a car or a cat I saw?",
        "12321",
        "Not a palindrome"
    };
    
    printf("\nChecking additional examples:\n");
    
    for (int i = 0; i < sizeof(examples) / sizeof(examples[0]); i++) {
        int result = isPalindrome(examples[i]);
        printResult(examples[i], result);
    }
}

// Call additional examples to showcase functionality
int mainExample(){
    checkMoreExamples();
    return 0;
}