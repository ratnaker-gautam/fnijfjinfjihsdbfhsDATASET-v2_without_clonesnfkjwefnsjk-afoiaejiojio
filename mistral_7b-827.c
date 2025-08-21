//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: real-life
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

int main() {
    char password[128];
    int length, digits, upper, lower, special;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    length = (int) strlen(password);
    digits = lower = upper = special = 0;

    for (int i = 0; password[i]; i++) {
        password[i] = tolower(password[i]);

        if (isdigit(password[i])) {
            digits++;
        } else if (isalpha(password[i])) {
            if (isupper(password[i])) {
                upper++;
            } else {
                lower++;
            }
        } else if (strchr("!@#$%^&*()_+-=[]{}|;:,.<>?",\
                           password[i])) {
            special++;
        }
    }

    printf("Password Length: %d\n", length);
    printf("Digits: %d\n", digits);
    printf("Uppercase: %d\n", upper);
    printf("Lowercase: %d\n", lower);
    printf("Special Characters: %d\n", special);

    if (length < MIN_LENGTH) {
        printf("Password is too short!\n");
    } else {
        if (digits < MIN_DIGITS) {
            printf("Password must contain at least %d digits.\n", MIN_DIGITS);
        }
        if (upper < MIN_UPPER) {
            printf("Password must contain at least %d uppercase letters.\n", MIN_UPPER);
        }
        if (lower < MIN_LOWER) {
            printf("Password must contain at least %d lowercase letters.\n", MIN_LOWER);
        }
        if (special < MIN_SPECIAL) {
            printf("Password must contain at least %d special characters.\n", MIN_SPECIAL);
        }
        printf("Password is strong.\n");
    }

    return 0;
}