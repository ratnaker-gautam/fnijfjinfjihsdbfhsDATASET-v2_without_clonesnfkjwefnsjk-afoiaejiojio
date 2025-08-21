//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 32

int main(int argc, char *argv[]) {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length, i;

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

    // Check for complexity
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else {
            has_special = 1;
        }
    }

    // Check for at least one uppercase, one lowercase, one digit, and one special character
    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        printf("Password is not complex enough.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}