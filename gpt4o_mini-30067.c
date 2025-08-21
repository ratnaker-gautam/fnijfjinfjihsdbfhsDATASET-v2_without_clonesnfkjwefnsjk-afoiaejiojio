//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to reverse a string using recursion
void reverseString(char *str, int start, int end) {
    if (start >= end) {
        return;
    }
    // Swap characters
    char temp = str[start];
    str[start] = str[end];
    str[end] = temp;

    // Recursive call
    reverseString(str, start + 1, end - 1);
}

// Function to change the case of the string recursively
void changeCase(char *str, int index) {
    if (str[index] == '\0') {
        return;
    }
    if (isupper(str[index])) {
        str[index] = tolower(str[index]);
    } else if (islower(str[index])) {
        str[index] = toupper(str[index]);
    }
    changeCase(str, index + 1);
}

// Function to calculate the length of the string recursively
int stringLength(const char *str) {
    if (*str == '\0') {
        return 0;
    }
    return 1 + stringLength(str + 1);
}

// Function to count vowels in the string recursively
int countVowels(const char *str) {
    if (*str == '\0') {
        return 0;
    }
    int count = (strchr("aeiouAEIOU", *str) != NULL) ? 1 : 0;
    return count + countVowels(str + 1);
}

// Main function to demonstrate string manipulation
int main() {
    char str[256];

    printf("Enter a string (up to 255 characters): ");
    fgets(str, sizeof(str), stdin);
    
    // Remove newline character if present
    str[strcspn(str, "\n")] = '\0';

    // Display the original string
    printf("Original string: %s\n", str);

    // Reverse the string
    int length = stringLength(str);
    reverseString(str, 0, length - 1);
    printf("Reversed string: %s\n", str);

    // Change the case of the original string back
    reverseString(str, 0, length - 1); // Re-reverse to get original back for case change
    changeCase(str, 0);
    printf("String with changed case: %s\n", str);

    // Calculate string length
    printf("Length of the string: %d\n", length);

    // Count vowels
    int vowels = countVowels(str);
    printf("Number of vowels in the string: %d\n", vowels);

    return 0;
}