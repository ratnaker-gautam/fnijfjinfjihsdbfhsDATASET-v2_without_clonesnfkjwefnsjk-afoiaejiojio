//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

// Function to check if a string is palindrome
int is_palindrome(char str[], int start, int end) {
    while (start < end) {
        // If the characters are not same, return false
        if (str[start] != str[end]) {
            return 0;
        }

        // Move start index towards left and end index towards right
        start++;
        end--;
    }

    return 1;
}

// Function to remove spaces and convert to lowercase
void process_string(char str[]) {
    int length = strlen(str);
    int i;

    // Loop through the string and process each character
    for (i = 0; i < length; i++) {
        // If the character is a space, skip it
        if (isspace(str[i])) {
            continue;
        }

        // Convert to lowercase
        str[i] = tolower(str[i]);
    }

    // Set the end of the string to null character
    str[length] = '\0';
}

// Function to check if a given word is palindrome
int check_palindrome(char str[]) {
    if (strlen(str) > MAX_LENGTH) {
        printf("Error: String too long to check.\n");
        return 0;
    }

    process_string(str);

    return is_palindrome(str, 0, strlen(str) - 1);
}

// Main function to read input and call check_palindrome function
int main() {
    char str[MAX_LENGTH];

    printf("Enter a word to check if it is a palindrome: ");
    fgets(str, MAX_LENGTH, stdin);

    // Remove newline character from the input
    str[strcspn(str, "\n")] = '\0';

    if (check_palindrome(str)) {
        printf("%s is a palindrome.\n", str);
    } else {
        printf("%s is not a palindrome.\n", str);
    }

    return 0;
}