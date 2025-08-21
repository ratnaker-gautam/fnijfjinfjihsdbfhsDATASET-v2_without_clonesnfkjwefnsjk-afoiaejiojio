//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int digit_count = 0;
    int special_count = 0;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    length = strlen(password);

    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }

    if (!isalpha(password[0])) {
        printf("Password must start with a letter.\n");
        return 1;
    }

    if (!isalpha(password[length - 1])) {
        printf("Password must end with a letter.\n");
        return 1;
    }

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                uppercase_count++;
            } else {
                lowercase_count++;
            }
        } else if (isdigit(password[i])) {
            digit_count++;
        } else {
            special_count++;
        }
    }

    if (uppercase_count == 0) {
        printf("Password must contain at least one uppercase letter.\n");
        return 1;
    }

    if (lowercase_count == 0) {
        printf("Password must contain at least one lowercase letter.\n");
        return 1;
    }

    if (digit_count == 0) {
        printf("Password must contain at least one digit.\n");
        return 1;
    }

    if (special_count == 0) {
        printf("Password must contain at least one special character.\n");
        return 1;
    }

    printf("Password is strong.\n");
    return 0;
}