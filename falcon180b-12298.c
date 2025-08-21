//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;

    // Prompt user for password
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from password
    password[strcspn(password, "\n")] = '\0';

    // Check password length
    if (strlen(password) < MIN_PASSWORD_LENGTH || strlen(password) > MAX_PASSWORD_LENGTH) {
        printf("Password length must be between %d and %d characters.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
        return 1;
    }

    // Check password strength
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_character = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (!isalnum(password[i])) {
            has_special_character = 1;
        }
    }

    int strength = 0;
    if (has_uppercase && has_lowercase && has_number && has_special_character) {
        strength = 4;
    } else if (has_uppercase && has_lowercase && has_number) {
        strength = 3;
    } else if (has_uppercase && has_lowercase && has_special_character) {
        strength = 3;
    } else if (has_uppercase && has_number && has_special_character) {
        strength = 3;
    } else if (has_lowercase && has_number && has_special_character) {
        strength = 3;
    } else if (has_uppercase && has_lowercase) {
        strength = 2;
    } else if (has_uppercase && has_number) {
        strength = 2;
    } else if (has_lowercase && has_number) {
        strength = 2;
    } else if (has_uppercase && has_special_character) {
        strength = 2;
    } else if (has_lowercase && has_special_character) {
        strength = 2;
    } else if (has_number && has_special_character) {
        strength = 2;
    } else if (has_uppercase || has_lowercase || has_number || has_special_character) {
        strength = 1;
    } else {
        strength = 0;
    }

    // Print password strength
    printf("Password strength: %d\n", strength);

    return 0;
}