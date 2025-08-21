//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;
    int strength = 0;
    char *strength_str = "Very Weak";

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        }
        else if (islower(password[i])) {
            lowercase = 1;
        }
        else if (isdigit(password[i])) {
            digit = 1;
        }
        else if (!isalnum(password[i])) {
            special = 1;
        }
    }

    if (length < 8) {
        strength = 1;
    }
    else if (length < 12) {
        strength = 2;
    }
    else if (length < 16) {
        strength = 3;
    }
    else {
        strength = 4;
    }

    if (uppercase && lowercase && digit && special) {
        strength++;
    }

    if (strength == 1) {
        strength_str = "Very Weak";
    }
    else if (strength == 2) {
        strength_str = "Weak";
    }
    else if (strength == 3) {
        strength_str = "Moderate";
    }
    else if (strength == 4) {
        strength_str = "Strong";
    }
    else if (strength == 5) {
        strength_str = "Very Strong";
    }

    printf("Password strength: %s\n", strength_str);

    return 0;
}