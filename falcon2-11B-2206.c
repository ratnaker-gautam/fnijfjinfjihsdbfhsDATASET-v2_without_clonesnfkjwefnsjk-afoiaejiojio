//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: shocked
#include <stdio.h>
#include <ctype.h>

int main() {
    char password[100];
    int i, length = 0;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character at the end of the input
    password[strcspn(password, "\n")] = '\0';

    // Check for minimum length requirement
    if (strlen(password) < 8) {
        printf("Password is too short.\n");
        return 0;
    }

    // Check for at least one uppercase letter
    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            length++;
            break;
        }
    }
    if (length < 1) {
        printf("Password does not contain any uppercase letters.\n");
        return 0;
    }

    // Check for at least one lowercase letter
    length = 0;
    for (i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            length++;
            break;
        }
    }
    if (length < 1) {
        printf("Password does not contain any lowercase letters.\n");
        return 0;
    }

    // Check for at least one digit
    length = 0;
    for (i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            length++;
            break;
        }
    }
    if (length < 1) {
        printf("Password does not contain any digits.\n");
        return 0;
    }

    // Check for at least one special character
    length = 0;
    for (i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            length++;
            break;
        }
    }
    if (length < 1) {
        printf("Password does not contain any special characters.\n");
        return 0;
    }

    // If all requirements are met, the password is strong
    printf("Password is strong.\n");

    return 0;
}