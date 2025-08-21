//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 32

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    length = strlen(password);

    // Check password length
    if (length < 8) {
        printf("Password is too short.\n");
    } else if (length > MAX_PASSWORD_LENGTH) {
        printf("Password is too long.\n");
    } else {
        // Check password strength
        int has_uppercase = 0;
        int has_lowercase = 0;
        int has_number = 0;
        int has_special_char = 0;

        for (int i = 0; i < length; i++) {
            char c = tolower(password[i]);

            if (isalpha(c)) {
                if (isupper(c)) {
                    has_uppercase = 1;
                } else {
                    has_lowercase = 1;
                }
            } else if (isdigit(c)) {
                has_number = 1;
            } else if (!isalnum(c)) {
                has_special_char = 1;
            }
        }

        // Check for required character types
        if (!has_uppercase) {
            printf("Password must contain at least one uppercase letter.\n");
        } else if (!has_lowercase) {
            printf("Password must contain at least one lowercase letter.\n");
        } else if (!has_number) {
            printf("Password must contain at least one number.\n");
        } else if (!has_special_char) {
            printf("Password must contain at least one special character.\n");
        } else {
            printf("Password is strong.\n");
        }
    }

    return 0;
}