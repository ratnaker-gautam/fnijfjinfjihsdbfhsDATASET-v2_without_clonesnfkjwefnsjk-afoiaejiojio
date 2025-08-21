//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 20
#define MIN_LOWER_CASE 1
#define MIN_UPPER_CASE 1
#define MIN_NUMERIC 1
#define MIN_SPECIAL 1

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int lower = 0;
    int upper = 0;
    int numeric = 0;
    int special = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (isalpha(password[i])) {
            if (islower(password[i])) {
                lower++;
            } else {
                upper++;
            }
        } else if (isdigit(password[i])) {
            numeric++;
        } else {
            special++;
        }
    }

    if (strlen(password) < MIN_PASSWORD_LENGTH) {
        printf("Your password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    if (lower < MIN_LOWER_CASE) {
        printf("Your password must contain at least %d lowercase letters.\n", MIN_LOWER_CASE);
        return 1;
    }

    if (upper < MIN_UPPER_CASE) {
        printf("Your password must contain at least %d uppercase letters.\n", MIN_UPPER_CASE);
        return 1;
    }

    if (numeric < MIN_NUMERIC) {
        printf("Your password must contain at least %d numeric digits.\n", MIN_NUMERIC);
        return 1;
    }

    if (special < MIN_SPECIAL) {
        printf("Your password must contain at least %d special characters.\n", MIN_SPECIAL);
        return 1;
    }

    printf("Your password is strong!\n");

    return 0;
}