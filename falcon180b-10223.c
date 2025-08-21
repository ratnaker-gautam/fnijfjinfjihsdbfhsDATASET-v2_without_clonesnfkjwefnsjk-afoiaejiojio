//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: dynamic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    int length = strlen(password);
    int uppercase_count = 0, lowercase_count = 0, digit_count = 0, special_count = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            uppercase_count++;
        } else if (islower(c)) {
            lowercase_count++;
        } else if (isdigit(c)) {
            digit_count++;
        } else if (isalnum(c)) {
            special_count++;
        }
    }

    int complexity = 0;

    if (length >= 8) {
        complexity++;
    }

    if (uppercase_count > 0) {
        complexity++;
    }

    if (lowercase_count > 0) {
        complexity++;
    }

    if (digit_count > 0) {
        complexity++;
    }

    if (special_count > 0) {
        complexity++;
    }

    printf("Password strength: ");

    if (complexity == 0) {
        printf("Very weak\n");
    } else if (complexity == 1) {
        printf("Weak\n");
    } else if (complexity == 2) {
        printf("Moderate\n");
    } else if (complexity == 3) {
        printf("Strong\n");
    } else {
        printf("Very strong\n");
    }

    return 0;
}