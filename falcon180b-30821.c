//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Dennis Ritchie
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase = 0, lowercase = 0, digit = 0, special = 0;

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

    // Check for digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit = 1;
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

    // Print password strength
    printf("Password strength: ");
    if (length < 8) {
        printf("Weak\n");
    } else if (length >= 8 && length < 12) {
        printf("Moderate\n");
    } else if (length >= 12 &&!uppercase &&!lowercase &&!digit &&!special) {
        printf("Weak\n");
    } else if (length >= 12 && (uppercase || lowercase || digit || special)) {
        printf("Strong\n");
    } else {
        printf("Very strong\n");
    }

    return 0;
}