//Falcon2-11B DATASET v1.0 Category: Palindrome Checker ; Style: optimized
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

// Function to check if a string is a palindrome
bool isPalindrome(const char* str) {
    // Check if the length of the string is odd
    if (strlen(str) % 2!= 0) {
        return false;
    }

    // Initialize two pointers
    int i = 0, j = strlen(str) - 1;

    // Compare characters at the two pointers
    while (i < j) {
        if (str[i]!= str[j]) {
            return false;
        }

        // Move the pointers towards the center
        i++;
        j--;
    }

    // If the loop completes without returning, the string is a palindrome
    return true;
}

// Function to check if a string is a palindrome and print a message
void checkPalindrome(const char* str) {
    if (isPalindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }
}

// Function to check if a string is a palindrome and print the count of occurrences
void countPalindrome(const char* str) {
    int count = 0;
    for (int i = 0; i < strlen(str); i++) {
        int j = i;
        while (j < strlen(str) && str[j] == str[i]) {
            j++;
        }
        count += j - i;
    }
    printf("The string contains %d palindrome substring(s).\n", count);
}

int main() {
    // Test the palindrome checker function
    const char* str = "racecar";
    checkPalindrome(str);

    // Test the count palindrome function
    const char* str2 = "Able was I ere I saw Elba";
    countPalindrome(str2);

    return 0;
}