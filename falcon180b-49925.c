//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length, uppercase_count, lowercase_count, digit_count, special_count, total_count;
    int i;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    // Check if password contains uppercase letters
    uppercase_count = 0;
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase_count++;
        }
    }

    // Check if password contains lowercase letters
    lowercase_count = 0;
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase_count++;
        }
    }

    // Check if password contains digits
    digit_count = 0;
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }

    // Check if password contains special characters
    special_count = 0;
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_count++;
        }
    }

    total_count = uppercase_count + lowercase_count + digit_count + special_count;

    if (total_count >= 4) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}