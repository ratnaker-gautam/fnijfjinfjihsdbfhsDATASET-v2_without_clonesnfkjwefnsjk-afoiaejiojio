//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char password[100];
    int len = 0;

    // Prompt the user to enter a password
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character at the end of the password
    password[strcspn(password, "\n")] = '\0';

    // Check if the password is at least 8 characters long
    if (strlen(password) < 8) {
        printf("Weak password! (length)\n");
        return 0;
    }

    // Check if the password contains at least one lowercase letter
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            len++;
            break;
        }
    }
    if (len == 0) {
        printf("Weak password! (lowercase)\n");
        return 0;
    }

    // Check if the password contains at least one uppercase letter
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            len++;
            break;
        }
    }
    if (len == 0) {
        printf("Weak password! (uppercase)\n");
        return 0;
    }

    // Check if the password contains at least one digit
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            len++;
            break;
        }
    }
    if (len == 0) {
        printf("Weak password! (digit)\n");
        return 0;
    }

    // Check if the password contains at least one special character
    for (int i = 0; i < strlen(password); i++) {
        if (!isalnum(password[i])) {
            len++;
            break;
        }
    }
    if (len == 0) {
        printf("Weak password! (special character)\n");
        return 0;
    }

    // If the password meets all criteria, it's strong
    printf("Strong password!\n");

    return 0;
}