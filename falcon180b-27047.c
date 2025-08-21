//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: retro
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32
#define LOWERCASE_CHARACTERS "abcdefghijklmnopqrstuvwxyz"
#define UPPERCASE_CHARACTERS "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define NUMERIC_CHARACTERS "0123456789"
#define SPECIAL_CHARACTERS "!@#$%^&*()_+-=[]{}|;':\",.<>/?"

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int password_length;
    int lowercase_count = 0;
    int uppercase_count = 0;
    int numeric_count = 0;
    int special_count = 0;
    int total_count = 0;

    // Prompt user for password
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    password_length = strlen(password);

    // Check if password meets minimum length requirement
    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    // Check for lowercase characters
    for (int i = 0; i < password_length; i++) {
        if (strchr(LOWERCASE_CHARACTERS, tolower(password[i]))!= NULL) {
            lowercase_count++;
        }
    }

    // Check for uppercase characters
    for (int i = 0; i < password_length; i++) {
        if (strchr(UPPERCASE_CHARACTERS, toupper(password[i]))!= NULL) {
            uppercase_count++;
        }
    }

    // Check for numeric characters
    for (int i = 0; i < password_length; i++) {
        if (strchr(NUMERIC_CHARACTERS, password[i])!= NULL) {
            numeric_count++;
        }
    }

    // Check for special characters
    for (int i = 0; i < password_length; i++) {
        if (strchr(SPECIAL_CHARACTERS, password[i])!= NULL) {
            special_count++;
        }
    }

    // Calculate total count of required characters
    total_count = lowercase_count + uppercase_count + numeric_count + special_count;

    // Check if password meets all requirements
    if (total_count >= 4) {
        printf("Password strength: Strong\n");
    } else if (total_count >= 3) {
        printf("Password strength: Medium\n");
    } else {
        printf("Password strength: Weak\n");
    }

    return 0;
}