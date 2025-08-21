//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char* password) {
    // Check for minimum length
    if (strlen(password) < 8) {
        return 0;
    }

    // Check for special characters
    if (strchr(password, '!') == NULL && strchr(password, '@') == NULL && strchr(password, '#') == NULL && strchr(password, '$') == NULL && strchr(password, '%') == NULL && strchr(password, '^') == NULL && strchr(password, '&') == NULL && strchr(password, '*') == NULL && strchr(password, '(') == NULL && strchr(password, ')') == NULL && strchr(password, '|') == NULL && strchr(password, '+') == NULL && strchr(password, '-') == NULL && strchr(password, '=') == NULL) {
        return 0;
    }

    // Check for uppercase and lowercase characters
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            continue;
        } else if (islower(password[i])) {
            continue;
        } else {
            return 0;
        }
    }

    // Check for digits
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            continue;
        } else {
            return 0;
        }
    }

    // Check for consecutive characters
    for (int i = 1; i < strlen(password); i++) {
        if (password[i] == password[i - 1]) {
            return 0;
        }
    }

    // Check for repeating characters
    for (int i = 0; i < strlen(password); i++) {
        if (password[i] == password[i + 1]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character

    if (checkPasswordStrength(password)) {
        printf("Strong password!\n");
    } else {
        printf("Weak password!\n");
    }

    return 0;
}