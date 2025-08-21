//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

void clean_string(char* src, char* dest) {
    int j = 0;
    for(int i = 0; src[i] != '\0'; i++) {
        if(isalnum(src[i])) { // Check if the character is alphanumeric
            dest[j++] = tolower(src[i]); // Convert to lowercase and add to dest
        }
    }
    dest[j] = '\0'; // Null terminate the cleaned string
}

int is_palindrome(const char* str) {
    int left = 0;
    int right = strlen(str) - 1;
    
    while(left < right) {
        if(str[left] != str[right]) {
            return 0; // Not a palindrome
        }
        left++;
        right--;
    }
    return 1; // Is a palindrome
}

void user_input(char* buffer) {
    printf("Enter a string (up to %d characters): ", MAX_LENGTH);
    if(fgets(buffer, MAX_LENGTH, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove the newline character
    } else {
        fprintf(stderr, "Error reading input.\n");
    }
}

int main() {
    char input[MAX_LENGTH];
    char cleaned_input[MAX_LENGTH];

    user_input(input);

    clean_string(input, cleaned_input);

    if(is_palindrome(cleaned_input)) {
        printf("The cleaned input is a palindrome: \"%s\"\n", cleaned_input);
    } else {
        printf("The cleaned input is not a palindrome: \"%s\"\n", cleaned_input);
    }

    return 0;
}