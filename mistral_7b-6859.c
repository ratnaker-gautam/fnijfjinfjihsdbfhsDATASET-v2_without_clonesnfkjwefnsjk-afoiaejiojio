//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: immersive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void print_welcome_message() {
    printf("\n*************************************************\n");
    printf("*                                               *\n");
    printf("*       Welcome to The Enchanted Mirror of       *\n");
    printf("*         Palindromes!                          *\n");
    printf("*                                               *\n");
    printf("*************************************************\n");
}

int is_palindrome(char str[], int start, int end) {
    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

void check_palindrome(char str[]) {
    int length = strlen(str);
    if (is_palindrome(str, 0, length - 1)) {
        printf("\n%s is a Palindrome!", str);
    } else {
        printf("\n%s is not a Palindrome.", str);
    }
}

void process_user_input() {
    char input[MAX_LENGTH];

    printf("\nEnter a string to check for Palindrome: ");
    fgets(input, MAX_LENGTH, stdin);

    // Remove the newline character from fgets input
    input[strcspn(input, "\n")] = '\0';

    check_palindrome(input);
}

int main() {
    print_welcome_message();
    process_user_input();
    return 0;
}