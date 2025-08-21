//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function prototypes
void removeSpacesAndLowerCase(char *str);
int isPalindrome(const char *str);
void getStringInput(char *str, int max_len);
void displayResult(const char *str, int is_palindrome);

int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Palindrome Checker Program!\n");
    printf("Please enter a string (maximum %d characters):\n", MAX_LENGTH - 1);
    
    // Get input from the user
    getStringInput(input, MAX_LENGTH);
    
    // Check if the provided string is a palindrome
    int result = isPalindrome(input);
    
    // Display the result
    displayResult(input, result);
    
    return 0;
}

// Function to remove spaces and convert the string to lowercase
void removeSpacesAndLowerCase(char *str) {
    int i = 0, j = 0;
    char temp[MAX_LENGTH];
    while (str[i]) {
        if (!isspace(str[i])) {
            temp[j++] = tolower(str[i]);
        }
        i++;
    }
    temp[j] = '\0'; // Null-terminate the temporary string
    strcpy(str, temp); // Copy temp back to str
}

// Function to check if a string is a palindrome
int isPalindrome(const char *str) {
    char temp[MAX_LENGTH];
    strcpy(temp, str); // Copy the original string
    removeSpacesAndLowerCase(temp); // Clean up the string

    int len = strlen(temp);
    for (int i = 0; i < len / 2; ++i) {
        if (temp[i] != temp[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It is a palindrome
}

// Function to get user input safely
void getStringInput(char *str, int max_len) {
    // Use fgets to prevent buffer overflow
    fgets(str, max_len, stdin);
    // Remove newline character if it's present
    size_t length = strlen(str);
    if (length > 0 && str[length - 1] == '\n') {
        str[length - 1] = '\0';
    }
}

// Function to display the result
void displayResult(const char *str, int is_palindrome) {
    if (is_palindrome) {
        printf("\"%s\" is a palindrome!\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

// End of the program