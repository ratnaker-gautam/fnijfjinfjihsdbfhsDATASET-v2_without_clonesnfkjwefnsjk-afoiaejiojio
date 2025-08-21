//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: excited
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 101

void reverse_string(char *str, int start, int end) {
    char temp;
    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}

int is_palindrome(char *str, int length) {
    if (length <= 0) {
        return 1; // Empty or single character strings are palindromes
    }

    if (length == 1) {
        return 1; // One character strings are palindromes
    }

    if (tolower(str[0]) != tolower(str[length - 1])) {
        return 0; // Odd length palindromes have their middle character as a comparator
    }

    reverse_string(str, 0, length - 1); // Reverse the first half of the string

    for (int i = 0; i < length / 2; i++) {
        if (tolower(str[i]) != tolower(str[length - i - 1])) {
            return 0; // If any pair of characters don't match, it's not a palindrome
        }
    }

    return 1; // If we made it here, the string is a palindrome
}

int main() {
    char input[MAX_SIZE];
    printf("Enter a string in an excited way: ");
    fgets(input, MAX_SIZE, stdin); // Read user input with some excitement!

    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    if (is_palindrome(input, strlen(input))) {
        printf("Yippee! That's a palindrome!\n");
    } else {
        printf("No way! That's not a palindrome.\n");
    }

    return 0;
}