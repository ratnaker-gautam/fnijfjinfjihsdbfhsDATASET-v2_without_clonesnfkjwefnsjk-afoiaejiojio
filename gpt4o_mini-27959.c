//GPT-4o-mini DATASET v1.0 Category: Palindrome Checker ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 1024

void neon_lit(int line_number) {
    printf(">> Line %d: ", line_number);
}

void encrypt_input(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        // Simple encryption: shift character by a value (e.g., 3)
        input[i] = (input[i] + 3);
    }
}

void decrypt_input(char *input) {
    for (int i = 0; input[i] != '\0'; i++) {
        // Simple decryption: shift character back by the same value
        input[i] = (input[i] - 3);
    }
}

void sanitize_input(char *input, char *sanitized) {
    int j = 0;
    for (int i = 0; input[i] != '\0'; i++) {
        if (isalnum(input[i])) {
            sanitized[j++] = tolower(input[i]);
        }
    }
    sanitized[j] = '\0';
}

int is_palindrome(const char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        if (str[i] != str[len - 1 - i]) {
            return 0; // Not a palindrome
        }
    }
    return 1; // It's a palindrome
}

int main() {
    char input[MAX_LENGTH];
    char sanitized[MAX_LENGTH];

    neon_lit(1);
    printf("Welcome to the Neon Underbelly Palindrome Checker!\n");
    neon_lit(2);
    printf("Input your string to decrypt and check its palindrome status: \n");

    neon_lit(3);
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    neon_lit(4);
    printf("Encrypting your input...\n");
    encrypt_input(input);
    
    neon_lit(5);
    printf("Encrypted Input: %s\n", input);

    neon_lit(6);
    printf("Decrypting for palindrome check...\n");
    decrypt_input(input);
    
    neon_lit(7);
    printf("Decrypted Input: %s\n", input);

    sanitize_input(input, sanitized);

    neon_lit(8);
    printf("Sanitized Input: %s\n", sanitized);

    if (is_palindrome(sanitized)) {
        neon_lit(9);
        printf("Result: The string is a palindrome! Embrace the chaos.\n");
    } else {
        neon_lit(10);
        printf("Result: The string is not a palindrome. Time to rethink your existence...\n");
    }

    neon_lit(11);
    printf("Thanks for entering the digital void. Until next time...\n");
    return 0;
}