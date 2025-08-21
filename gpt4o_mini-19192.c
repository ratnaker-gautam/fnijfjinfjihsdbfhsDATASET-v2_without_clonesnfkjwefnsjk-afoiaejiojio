//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: irregular
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function prototypes
void convert_to_lowercase(char *str);
int is_palindrome(const char *str);
void remove_non_alphanumeric(char *str);
void get_user_input(char *buffer, int size);

// Main function starts here
int main() {
    // Buffer for reading user input
    char user_input[256];

    // Get user input
    printf("Enter a phrase to check if it's a palindrome: ");
    get_user_input(user_input, sizeof(user_input));

    // Process input to check for palindrome
    remove_non_alphanumeric(user_input);
    convert_to_lowercase(user_input);

    // Check if the processed string is a palindrome
    if (is_palindrome(user_input)) {
        printf("The phrase \"%s\" is a palindrome!\n", user_input);
    } else {
        printf("The phrase \"%s\" is NOT a palindrome.\n", user_input);
    }

    return 0; // End of program
}

// Function to remove non-alphanumeric characters from the string
void remove_non_alphanumeric(char *str) {
    char temp[256];
    int j = 0;
    // Loop through each character in the string
    for (int i = 0; str[i]; i++) {
        // Check if the character is alphanumeric
        if (isalnum((unsigned char)str[i])) {
            // Add it to the temporary string if it is
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0'; // Null-terminate the temporary string
    strcpy(str, temp); // Copy the cleaned string back into the original
}

// Function to convert a string to lowercase
void convert_to_lowercase(char *str) {
    // Loop through the string and convert each character
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

// Function to check if the given string is a palindrome
int is_palindrome(const char *str) {
    int left = 0; // Start pointer
    int right = strlen(str) - 1; // End pointer
    // Loop until the pointers meet in the middle
    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

// Function to get user input (with safety to avoid overflow)
void get_user_input(char *buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        // Remove newline if present
        buffer[strcspn(buffer, "\n")] = 0;
    }
}