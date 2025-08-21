//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 20

int main() {
    char password[MAX_PASSWORD_LENGTH+1] = "";
    int password_length;
    int strength;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH+1, stdin);
    password_length = strlen(password);

    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    strength = 0;

    if (password_length >= 8) {
        strength++;
    }

    if (isalpha(password[0]) && isalpha(password[password_length-1])) {
        strength++;
    }

    if (isdigit(password[0]) || isdigit(password[password_length-1])) {
        strength++;
    }

    if (isupper(password[0]) && islower(password[password_length-1])) {
        strength++;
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