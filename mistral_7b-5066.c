//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 101

// Function to check if a string is palindrome
int is_palindrome(char str[], int start, int end) {
    while (start < end) {
        if (tolower(str[start]) != tolower(str[end])) {
            return 0;
        }
        start++;
        end--;
    }
    return 1;
}

// Function to remove spaces and check for empty string
int check_string(char str[]) {
    int i = 0;
    while (str[i] != '\0') {
        if (str[i] == ' ') {
            int j = i + 1;
            while (str[j] == ' ') j++;
            if (j >= strlen(str)) return 0;
            int len = strlen(str + i + 1);
            if (is_palindrome(str + i + 1, i + 1, i + len)) {
                memmove(str, str + i + 1, strlen(str + i + 1) + 1);
                i -= (strlen(str + i + 1) - 1);
                continue;
            }
        }
        i++;
    }
    return 1;
}

int main() {
    char input[MAX_LENGTH];
    printf("Enter a string: ");
    fgets(input, MAX_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (!check_string(input)) {
        printf("Invalid input! Please enter a string without spaces.\n");
        return 0;
    }
    if (is_palindrome(input, 0, strlen(input) - 1)) {
        printf("%s is a palindrome.\n", input);
    } else {
        printf("%s is not a palindrome.\n", input);
    }
    return 0;
}