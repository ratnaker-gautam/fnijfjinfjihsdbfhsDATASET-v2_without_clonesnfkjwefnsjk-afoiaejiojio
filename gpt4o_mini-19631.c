//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void print_line(char c, int n) {
    for(int i = 0; i < n; i++) {
        putchar(c);
    }
    putchar('\n');
}

void welcome_message() {
    print_line('=', 30);
    printf("      Welcome to Palindrome Checker\n");
    print_line('=', 30);
    printf("Check if a word, phrase, or number reads the same backwards and forwards!\n");
    print_line('=', 30);
}

char* clean_input(const char* input, char* cleaned) {
    int j = 0, n = strlen(input);
    for(int i = 0; i < n; i++) {
        if(isalnum(input[i])) {
            cleaned[j++] = tolower(input[i]);
        }
    }
    cleaned[j] = '\0';
    return cleaned;
}

int is_palindrome(const char* str) {
    int len = strlen(str);
    for(int i = 0; i < len / 2; i++) {
        if(str[i] != str[len - i - 1]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

void check_palindrome() {
    char input[MAX_LENGTH];
    char cleaned[MAX_LENGTH];

    printf("Enter a word, phrase, or number: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    clean_input(input, cleaned);

    if(is_palindrome(cleaned)) {
        printf("'%s' is a palindrome!\n", input);
    } else {
        printf("'%s' is not a palindrome!\n", input);
    }
}

int main() {
    welcome_message();

    char continue_checking;

    do {
        check_palindrome();
        printf("Do you want to check another? (y/n): ");
        scanf(" %c", &continue_checking); // Space before %c to skip whitespace
        getchar(); // Clear newline character from input buffer
    } while(continue_checking == 'y' || continue_checking == 'Y');

    print_line('=', 30);
    printf("      Thank you for using the Palindrome Checker!\n");
    print_line('=', 30);

    return 0;
}