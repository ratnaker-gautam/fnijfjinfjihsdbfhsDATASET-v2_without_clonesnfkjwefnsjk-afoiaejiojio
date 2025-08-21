//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#define PASSWORD_MIN_LENGTH 8
#define PASSWORD_MAX_LENGTH 32
#define PASSWORD_HAS_UPPERCASE (1 << 0)
#define PASSWORD_HAS_LOWERCASE (1 << 1)
#define PASSWORD_HAS_NUMBER (1 << 2)
#define PASSWORD_HAS_SPECIAL_CHAR (1 << 3)
#define PASSWORD_HAS_NON_ALPHANUMERIC (1 << 4)

int main() {
    char password[PASSWORD_MAX_LENGTH + 1];
    int password_strength;
    int i;

    printf("Enter your password (minimum %d characters): ", PASSWORD_MIN_LENGTH);
    fgets(password, PASSWORD_MAX_LENGTH + 1, stdin);
    password[strcspn(password, "\n")] = '\0'; // remove newline character

    password_strength = 0;

    if (strlen(password) >= PASSWORD_MIN_LENGTH) {
        password_strength |= PASSWORD_HAS_NON_ALPHANUMERIC;
    }

    for (i = 0; i < strlen(password); i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                password_strength |= PASSWORD_HAS_UPPERCASE;
            } else if (islower(password[i])) {
                password_strength |= PASSWORD_HAS_LOWERCASE;
            }
        } else if (isdigit(password[i])) {
            password_strength |= PASSWORD_HAS_NUMBER;
        } else {
            password_strength |= PASSWORD_HAS_SPECIAL_CHAR;
        }
    }

    if (password_strength == 0) {
        printf("Invalid password.\n");
        return 1;
    } else {
        printf("Password strength: ");
        if (password_strength & PASSWORD_HAS_UPPERCASE) {
            printf("Uppercase letter found. ");
        }
        if (password_strength & PASSWORD_HAS_LOWERCASE) {
            printf("Lowercase letter found. ");
        }
        if (password_strength & PASSWORD_HAS_NUMBER) {
            printf("Number found. ");
        }
        if (password_strength & PASSWORD_HAS_SPECIAL_CHAR) {
            printf("Special character found. ");
        }
        printf("\n");
    }

    return 0;
}