//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_PASSWORD_LENGTH 64

// Function to check if a character is a letter
bool is_letter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Function to check if a character is a digit
bool is_digit(char c) {
    return c >= '0' && c <= '9';
}

// Function to check if a character is a special character
bool is_special_char(char c) {
    return!is_letter(c) &&!is_digit(c);
}

// Function to check if a password contains at least one letter, one digit, and one special character
bool is_valid_password(char *password) {
    int has_letter = 0, has_digit = 0, has_special_char = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (is_letter(password[i])) {
            has_letter = 1;
        }
        else if (is_digit(password[i])) {
            has_digit = 1;
        }
        else if (is_special_char(password[i])) {
            has_special_char = 1;
        }
    }
    return has_letter && has_digit && has_special_char;
}

// Function to generate a random password
void generate_password(char *password, int length) {
    const char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < length; i++) {
        password[i] = charset[rand() % strlen(charset)];
    }
    password[length] = '\0';
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = rand() % MAX_PASSWORD_LENGTH + 8; // Generate a random password length between 8 and 64 characters
    generate_password(password, length);
    printf("Generated password: %s\n", password);
    if (is_valid_password(password)) {
        printf("Password is valid.\n");
    }
    else {
        printf("Password is not valid.\n");
    }
    return 0;
}