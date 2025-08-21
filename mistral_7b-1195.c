//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 1000

// Function to check if a string is palindrome
int is_palindrome(char *str) {
    int start = 0;
    int end = strlen(str) - 1;

    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }

    return 1;
}

// Function to reverse a string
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

// Function to print a string in a mirror fashion
void print_mirror(char *str) {
    int len = strlen(str);
    int i;

    for (i = len - 1; i >= 0; i--) {
        printf("%c", str[i]);
    }

    printf(" %s\n", str);
}

int main() {
    char input[MAX_LENGTH];
    int length;

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);

    length = strlen(input);

    if (length > MAX_LENGTH - 1) {
        printf("Error: String too long.\n");
        return 1;
    }

    input[length] = '\0'; // Remove newline character

    if (is_palindrome(input)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);

        // If the string is not a palindrome, print it in a mirror fashion
        printf("Here's a mirror image of your string: ");
        reverse_string(input, 0, length - 1);
        print_mirror(input);
    }

    return 0;
}