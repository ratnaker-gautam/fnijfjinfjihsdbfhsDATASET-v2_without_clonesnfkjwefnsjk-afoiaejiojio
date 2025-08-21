//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 256

void normalize_string(char *input, char *output){
    int j = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (isalnum(input[i])) {
            output[j++] = tolower(input[i]);
        }
    }
    output[j] = '\0'; // Null-terminate the normalized string
}

int is_palindrome(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // Is a palindrome
}

void character_frequency(char *str) {
    int freq[256] = {0}; // Frequency array for ASCII characters
    
    for (int i = 0; str[i] != '\0'; i++) {
        freq[(unsigned char) str[i]]++;
    }
    
    // Print character frequency
    printf("\nCharacter Frequency:\n");
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            printf("'%c' : %d\n", i, freq[i]);
        }
    }
}

int main() {
    char input[MAX_LEN];
    char normalized[MAX_LEN];

    printf("Welcome to the Palindrome Checker!\n");
    printf("Enter a string (up to %d characters): ", MAX_LEN - 1);
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character if present
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Normalize the input string
    normalize_string(input, normalized);

    // Check if the normalized string is a palindrome
    if (is_palindrome(normalized)) {
        printf("The string is a palindrome!\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    // Display character frequency
    character_frequency(normalized);

    printf("\nThank you for using the Palindrome Checker!\n");

    return 0;
}