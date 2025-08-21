//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: satisfied
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    // Check for minimum length
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    // Check for maximum length
    if (length > MAX_PASSWORD_LENGTH) {
        printf("Password is too long.\n");
        return 1;
    }

    // Check for special characters
    int special_chars = 0;
    int upper_case = 0;
    int lower_case = 0;
    int numbers = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                upper_case = 1;
            } else {
                lower_case = 1;
            }
        } else if (isdigit(c)) {
            numbers = 1;
        } else {
            special_chars = 1;
        }
    }

    // Check for at least one special character
    if (!special_chars) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    // Check for at least one uppercase letter
    if (!upper_case) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    // Check for at least one lowercase letter
    if (!lower_case) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    // Check for at least one number
    if (!numbers) {
        printf("Password must contain at least one number.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}