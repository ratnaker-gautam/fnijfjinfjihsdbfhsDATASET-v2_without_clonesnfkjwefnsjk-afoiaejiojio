//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MIN_LENGTH 10
#define MAX_LENGTH 20
#define MIN_UPPERCASE 2
#define MIN_LOWERCASE 2
#define MIN_DIGITS 2
#define MIN_SPECIAL 2

int main() {
    char password[MAX_LENGTH + 1];
    int length, uppercase, lowercase, digits, special;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    length = strlen(password);
    uppercase = 0;
    lowercase = 0;
    digits = 0;
    special = 0;

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase++;
        } else if (islower(password[i])) {
            lowercase++;
        } else if (isdigit(password[i])) {
            digits++;
        } else {
            special++;
        }
    }

    if (length < MIN_LENGTH) {
        printf("Password too short. Must be at least %d characters long.\n", MIN_LENGTH);
        return 1;
    }

    if (uppercase < MIN_UPPERCASE) {
        printf("Password must contain at least %d uppercase letters.\n", MIN_UPPERCASE);
        return 1;
    }

    if (lowercase < MIN_LOWERCASE) {
        printf("Password must contain at least %d lowercase letters.\n", MIN_LOWERCASE);
        return 1;
    }

    if (digits < MIN_DIGITS) {
        printf("Password must contain at least %d digits.\n", MIN_DIGITS);
        return 1;
    }

    if (special < MIN_SPECIAL) {
        printf("Password must contain at least %d special characters.\n", MIN_SPECIAL);
        return 1;
    }

    printf("Password is valid.\n");
    return 0;
}