//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password should be at least 8 characters long.\n");
        return 1;
    }

    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0) {
        printf("Password should contain at least one uppercase letter.\n");
        return 1;
    }

    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") == 0) {
        printf("Password should contain at least one lowercase letter.\n");
        return 1;
    }

    if (strspn(password, "0123456789") == 0) {
        printf("Password should contain at least one number.\n");
        return 1;
    }

    if (strspn(password, "!@#$%^&*()_-+=[]{}|;:,.<>/?") == 0) {
        printf("Password should contain at least one special character.\n");
        return 1;
    }

    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            if (i == 0 || i == length - 1) {
                printf("Password should not start or end with a number.\n");
                return 1;
            }
        } else if (isalpha(password[i])) {
            if (i == 0 || i == length - 1) {
                printf("Password should not start or end with a letter.\n");
                return 1;
            }
        }
    }

    printf("Password is strong.\n");
    return 0;
}