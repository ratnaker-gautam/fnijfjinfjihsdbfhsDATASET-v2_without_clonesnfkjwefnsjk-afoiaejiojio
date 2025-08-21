//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int complexity = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password must be at least 8 characters long.\n");
        return 1;
    }

    // Check for uppercase letters
    if (isupper(password[0])) {
        has_uppercase = 1;
    }

    // Check for lowercase letters
    if (islower(password[0])) {
        has_lowercase = 1;
    }

    // Check for numbers
    if (isdigit(password[0])) {
        has_number = 1;
    }

    // Check for special characters
    if (!isalnum(password[0])) {
        has_special = 1;
    }

    // Check for complexity
    if (has_uppercase && has_lowercase && has_number && has_special) {
        complexity = 4;
    } else if (has_uppercase && has_lowercase && has_number) {
        complexity = 3;
    } else if (has_uppercase && has_lowercase && has_special) {
        complexity = 3;
    } else if (has_uppercase && has_number && has_special) {
        complexity = 3;
    } else if (has_lowercase && has_number && has_special) {
        complexity = 3;
    } else if (has_uppercase && has_lowercase) {
        complexity = 2;
    } else if (has_uppercase && has_number) {
        complexity = 2;
    } else if (has_lowercase && has_number) {
        complexity = 2;
    } else if (has_uppercase && has_special) {
        complexity = 2;
    } else if (has_lowercase && has_special) {
        complexity = 2;
    } else if (has_number && has_special) {
        complexity = 2;
    } else {
        complexity = 1;
    }

    // Print complexity level
    printf("Password strength: ");
    for (int i = 0; i < complexity; i++) {
        printf("*");
    }
    printf("\n");

    return 0;
}