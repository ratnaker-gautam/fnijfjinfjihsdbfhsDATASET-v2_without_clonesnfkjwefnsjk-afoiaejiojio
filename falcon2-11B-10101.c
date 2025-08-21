//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: realistic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

// Function to check password strength
int isStrongPassword(char* password) {
    int length = strlen(password);

    // Check minimum length of password
    if (length < 6) {
        return 0;
    }

    // Check if the password contains at least one uppercase letter
    if (!isupper(password[0])) {
        return 0;
    }

    // Check if the password contains at least one lowercase letter
    if (!islower(password[0])) {
        return 0;
    }

    // Check if the password contains at least one digit
    if (!isdigit(password[0])) {
        return 0;
    }

    // Check if the password contains at least one special character
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            return 1;
        }
    }

    return 0;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    if (isStrongPassword(password)) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    return 0;
}