//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

int is_palindrome(char *str, int start, int end);
void print_star(int n);

int main() {
    char str[MAX_SIZE];
    int len;

    printf("Welcome to the Palindrome Checker, young grasshopper!\n");
    printf("Type in a word or a phrase and press enter to check if it's a palindrome:\n");

    fgets(str, sizeof(str), stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove newline character
    len = strlen(str);

    if (len % 2 == 0) {
        printf("You entered a %d-letter%s palindrome!\n", len, len > 1 ? "s" : "");
        if (is_palindrome(str, 0, len - 1))
            printf("It is indeed a palindrome!\n");
        else
            printf("I'm afraid that's not a palindrome.\n");
    } else {
        printf("Your %d-letter%s palindrome starts with '%s'.\n", len, len > 1 ? "s" : "", str);
        if (is_palindrome(str, 0, len - 1)) {
            printf("Mirror magic! It's a palindrome!\n");
        } else {
            printf("Nope, try again.\n");
        };
    };

    return 0;
}

int is_palindrome(char *str, int start, int end) {
    if (start >= end)
        return 1;

    if (str[start] != str[end]) {
        print_star(end - start);
        printf("The %s-letter%s '%s' and '%s' do not match! Palindrome failure!\n", start > 1 ? "inner" : "", start > 1 ? "s" : "", str + start, str + end);
        return 0;
    };

    return is_palindrome(str, start + 1, end - 1);
}

void print_star(int n) {
    int i;

    for (i = 0; i < n; i++)
        putchar('*');
}