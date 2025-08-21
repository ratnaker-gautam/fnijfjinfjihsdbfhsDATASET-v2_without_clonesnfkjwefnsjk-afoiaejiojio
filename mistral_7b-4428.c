//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MIN_DIGITS 2
#define MIN_UPPER 2
#define MIN_LOWER 2
#define MIN_SPECIAL 1

int check_password_strength(char *password) {
    int length = strlen(password);
    int digits = 0, upper = 0, lower = 0, special = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            digits++;
        }
        if (isupper(password[i])) {
            upper++;
        }
        if (islower(password[i])) {
            lower++;
        }
        if (!isalnum(password[i])) {
            special++;
        }
    }

    if (length < MIN_LENGTH) {
        return 0;
    }

    if (digits < MIN_DIGITS) {
        return 0;
    }

    if (upper < MIN_UPPER) {
        return 0;
    }

    if (lower < MIN_LOWER) {
        return 0;
    }

    if (special < MIN_SPECIAL) {
        return 0;
    }

    return 1;
}

int main() {
    char password[100];
    int strength;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    strength = check_password_strength(password);

    if (strength) {
        printf("Your password is strong!\n");
    } else {
        printf("Your password is weak. It should be at least %d characters long\n", MIN_LENGTH);
        printf("with at least %d digits, %d uppercase letters, %d lowercase letters,\n", MIN_DIGITS, MIN_UPPER, MIN_LOWER);
        printf("and %d special characters.\n", MIN_SPECIAL);
    }

    return 0;
}