//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Ken Thompson
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100
#define MIN_PASSWORD_LENGTH 8

#define HAS_UPPERCASE (1 << 0)
#define HAS_LOWERCASE (1 << 1)
#define HAS_NUMBER (1 << 2)
#define HAS_SPECIAL (1 << 3)

#define NUM_HAS_FLAGS 4

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int has_flags = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }

    if (isalpha(password[0])) {
        has_flags |= HAS_UPPERCASE;
    } else if (isdigit(password[0])) {
        has_flags |= HAS_NUMBER;
    }

    for (int i = 1; i < length; i++) {
        if (isalpha(password[i])) {
            has_flags |= HAS_LOWERCASE;
        } else if (isdigit(password[i])) {
            has_flags |= HAS_NUMBER;
        } else if (password[i] == '!' || password[i] == '@' || password[i] == '#' || password[i] == '%' || password[i] == '&' || password[i] == '*' || password[i] == '?') {
            has_flags |= HAS_SPECIAL;
        }
    }

    if (has_flags == 0) {
        printf("Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return 1;
    }

    printf("Password strength: ");

    if (has_flags & HAS_UPPERCASE) {
        printf("Uppercase letter: ");
    }

    if (has_flags & HAS_LOWERCASE) {
        printf("Lowercase letter: ");
    }

    if (has_flags & HAS_NUMBER) {
        printf("Number: ");
    }

    if (has_flags & HAS_SPECIAL) {
        printf("Special character: ");
    }

    printf("\n");

    return 0;
}