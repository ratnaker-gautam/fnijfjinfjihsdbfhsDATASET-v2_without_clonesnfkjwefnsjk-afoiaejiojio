//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int number_count = 0;
    int special_count = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase_count++;
        }
    }

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number_count++;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_count++;
        }
    }

    printf("Password strength: ");

    // Check if password is too short
    if (length < 8) {
        printf("Weak\n");
        return 0;
    }

    // Check for uppercase letters
    if (uppercase_count > 0) {
        printf("Stronger\n");
    }

    // Check for lowercase letters
    if (lowercase_count > 0) {
        printf("Stronger\n");
    }

    // Check for numbers
    if (number_count > 0) {
        printf("Stronger\n");
    }

    // Check for special characters
    if (special_count > 0) {
        printf("Stronger\n");
    }

    // If all checks pass, password is strong
    printf("Strong\n");

    return 0;
}