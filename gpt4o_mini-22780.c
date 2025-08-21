//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: inquisitive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int isStrongPassword(const char *password) {
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    const char *specialChars = "!@#$%^&*()-_=+{}[]|:;\"'<>,.?/";

    // Check the length of the password
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0; // Weak password - incorrect length
    }

    // Check each character of the password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else if (strchr(specialChars, password[i])) {
            hasSpecial = 1;
        }
    }

    // Determine if the password is strong based on criteria
    return hasUpper && hasLower && hasDigit && hasSpecial;
}

void evaluatePassword(const char *password) {
    if (isStrongPassword(password)) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. Consider enhancing it by:\n");
        if (strlen(password) < MIN_LENGTH) {
            printf("- Making it at least %d characters long.\n", MIN_LENGTH);
        }
        if (strlen(password) > MAX_LENGTH) {
            printf("- Shortening it to a maximum of %d characters.\n", MAX_LENGTH);
        }
        if (!strpbrk(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ")) {
            printf("- Including uppercase letters.\n");
        }
        if (!strpbrk(password, "abcdefghijklmnopqrstuvwxyz")) {
            printf("- Including lowercase letters.\n");
        }
        if (!strpbrk(password, "0123456789")) {
            printf("- Including at least one digit.\n");
        }
        if (!strpbrk(password, "!@#$%^&*()-_=+{}[]|:;\"'<>,.?/")) {
            printf("- Including at least one special character.\n");
        }
    }
}

int main() {
    char password[128];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove the newline character if present

    evaluatePassword(password);

    printf("Thank you for using the Password Strength Checker!\n");
    return 0;
}