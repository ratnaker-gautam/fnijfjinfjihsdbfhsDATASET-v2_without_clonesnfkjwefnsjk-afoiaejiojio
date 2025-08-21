//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: funny
#include <stdio.h>
#include <string.h>

// Function to check if two strings are equal from both ends while moving inwards
int is_palindrome_helper(char *str1, char *str2, int length) {
    int i = 0;
    while (i < length / 2) {
        if (str1[i] != str2[length - i - 1]) {
            return 0;
        }
        i++;
    }
    return 1;
}

// Function to check if a given string is a palindrome (even-length strings checked with recursion)
int is_palindrome_even(char *str) {
    if (strlen(str) <= 1) {
        return 1;
    }
    if (is_palindrome_helper(str, str + strlen(str) - 1, strlen(str) - 1)) {
        return 1;
    }
    return 0;
}

// Function to check if a given string is a palindrome (odd-length strings checked with recursion)
int is_palindrome_odd(char *str) {
    if (strlen(str) <= 1) {
        return 1;
    }
    if (str[0] != str[strlen(str) - 1]) {
        return 0;
    }
    return is_palindrome_helper(str + 1, str + strlen(str) - 1, strlen(str) - 2);
}

int main() {
    char input[101];
    printf("Welcome to the Palindrome Party 3000!\n");
    printf("Enter a string (max length 100): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    if (is_palindrome_even(input)) {
        printf("Your string is a palindrome (even-length)! Isn't that neat?\n");
    } else if (is_palindrome_odd(input)) {
        printf("Your string is a palindrome (odd-length)! That's rad, man!\n");
    } else {
        printf("Your string is not a palindrome. Bummer! Maybe try 'racecar' next time?\n");
    }
    return 0;
}