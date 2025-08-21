//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase = 0;
    int lowercase = 0;
    int numbers = 0;
    int specialChars = 0;
    int strength = 0;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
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

    // Check for numbers
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            numbers = 1;
            break;
        }
    }

    // Check for special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            specialChars = 1;
            break;
        }
    }

    if (length >= 8) {
        strength = 1;
    } else if (length >= 12) {
        strength = 2;
    } else if (length >= 16) {
        strength = 3;
    }

    if (uppercase && lowercase && numbers && specialChars) {
        strength++;
    }

    if (length >= 20) {
        strength++;
    }

    printf("Password strength: ");

    switch (strength) {
        case 0:
            printf("Very weak\n");
            break;
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}