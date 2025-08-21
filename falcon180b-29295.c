//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, uppercase = 0, lowercase = 0, digits = 0, special = 0;
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digits = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }

    // Calculate password strength
    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (uppercase && lowercase) {
        strength++;
    }
    if (digits) {
        strength++;
    }
    if (special) {
        strength++;
    }

    // Print password strength
    switch (strength) {
        case 0:
            printf("Very weak password\n");
            break;
        case 1:
            printf("Weak password\n");
            break;
        case 2:
            printf("Moderate password\n");
            break;
        case 3:
            printf("Strong password\n");
            break;
        case 4:
            printf("Very strong password\n");
            break;
    }

    return 0;
}