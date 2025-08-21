//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, has_uppercase = 0, has_lowercase = 0, has_digit = 0, has_special_char = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else {
            has_special_char = 1;
        }
    }

    int strength = 0;

    if (length >= 8) {
        strength++;
    }

    if (has_uppercase) {
        strength++;
    }

    if (has_lowercase) {
        strength++;
    }

    if (has_digit) {
        strength++;
    }

    if (has_special_char) {
        strength++;
    }

    printf("Password strength: ");

    if (strength == 0) {
        printf("Very Weak\n");
    } else if (strength == 1) {
        printf("Weak\n");
    } else if (strength == 2) {
        printf("Moderate\n");
    } else if (strength == 3) {
        printf("Strong\n");
    } else if (strength == 4) {
        printf("Very Strong\n");
    }

    return 0;
}