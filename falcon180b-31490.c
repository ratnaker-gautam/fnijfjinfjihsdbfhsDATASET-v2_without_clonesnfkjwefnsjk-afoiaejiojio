//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: puzzling
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

int main() {
    char password[MAX_PASSWORD_LENGTH + 1] = {0};
    int length = 0;
    int strength = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password is too short.\n");
        return 1;
    }

    if (length > MAX_PASSWORD_LENGTH) {
        printf("Password is too long.\n");
        return 1;
    }

    strength = 0;

    if (isalpha(password[0])) {
        has_uppercase = isupper(password[0]);
        has_lowercase = islower(password[0]);
    }

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_number = 1;
        } else if (isalpha(password[i])) {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase) {
        strength += 1;
    }

    if (has_uppercase || has_lowercase || has_number) {
        strength += 1;
    }

    if (has_special_char) {
        strength += 1;
    }

    if (strength == 0) {
        printf("Password is very weak.\n");
    } else if (strength == 1) {
        printf("Password is weak.\n");
    } else if (strength == 2) {
        printf("Password is moderate.\n");
    } else {
        printf("Password is strong.\n");
    }

    return 0;
}