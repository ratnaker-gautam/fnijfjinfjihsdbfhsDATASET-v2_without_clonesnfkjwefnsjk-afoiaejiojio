//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: retro
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 101

// Function to check if a string is palindrome
int is_palindrome(char *str, int start, int end) {
    while (start < end) {
        if (str[start] != str[end]) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

// Function to print the given string in reverse order
void print_reverse(char *str, int start) {
    if (*(str + start) != '\0') {
        print_reverse(str, start + 1);
        printf("%c", *(str + start));
    }
}

// Function to check if a given string is a palindrome
int check_palindrome(char *str) {
    int length = strlen(str);
    return is_palindrome(str, 0, length - 1);
}

int main() {
    char input[MAX_LENGTH];

    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    if (check_palindrome(input)) {
        printf("The given string is a palindrome.\n");
    } else {
        printf("The given string is not a palindrome.\n");
    }

    printf("Enter the string again to check it in reverse: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    printf("You entered: ");
    puts(input);

    printf("Reversed: ");
    print_reverse(input, 0);
    printf("\n");

    return 0;
}