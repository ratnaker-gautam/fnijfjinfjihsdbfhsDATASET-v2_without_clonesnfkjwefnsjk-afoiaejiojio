//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void remove_spaces(char *str) {
    char temp[MAX_LENGTH];
    int j = 0;
    
    for (int i = 0; str[i]; i++) {
        if (str[i] != ' ') {
            temp[j++] = str[i];
        }
    }
    temp[j] = '\0';
    strcpy(str, temp);
}

int is_palindrome(const char *str) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while (left < right) {
        if (str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // It is a palindrome
}

void get_user_input(char *str) {
    printf("Enter a string: ");
    fgets(str, MAX_LENGTH, stdin);
    str[strcspn(str, "\n")] = '\0'; // Remove trailing newline
}

void display_result(const char *str, int result) {
    if (result) {
        printf("\"%s\" is a palindrome!\n", str);
    } else {
        printf("\"%s\" is not a palindrome.\n", str);
    }
}

int main() {
    char input[MAX_LENGTH];
    int result;

    get_user_input(input);
    
    // Process the input
    to_lowercase(input);
    remove_spaces(input);
    
    // Check for palindrome
    result = is_palindrome(input);
    
    // Display the result
    display_result(input, result);

    return 0;
}