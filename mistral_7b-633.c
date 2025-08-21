//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: excited
#include <stdio.h>
#include <string.h>
#include <ctype.h>

// Function to check if a character is an alphabet or not
int is_alphabet(char c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
        return 1;
    else
        return 0;
}

// Function to reverse a string
void reverse_string(char *str, int start, int end) {
    char temp;
    if (start >= end)
        return;
    temp = str[start];
    str[start] = str[end];
    str[end] = temp;
    reverse_string(str, start + 1, end - 1);
}

// Function to check if a string is a palindrome
int is_palindrome(char *str) {
    int len = strlen(str);
    reverse_string(str, 0, len - 1);
    for (int i = 0; i < len / 2; i++) {
        if (tolower(str[i]) != tolower(str[len - i - 1])) {
            return 0;
        }
    }
    return 1;
}

// Function to print the result in an excited way
void print_result(char *str, int result) {
    if (result) {
        printf("\nYIPPEE!!! %s is a Palindrome. Hip Hip Hooray!\n", str);
    } else {
        printf("\nOops! %s is NOT a Palindrome. Better Luck Next Time!", str);
    }
}

int main() {
    char str[101];
    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0';
    if (is_palindrome(str)) {
        printf("The string is a Palindrome.\n");
    } else {
        printf("The string is NOT a Palindrome.\n");
    }
    print_result(str, is_palindrome(str));
    return 0;
}