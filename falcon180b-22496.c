//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length, uppercase, lowercase, digit, special;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    uppercase = lowercase = digit = special = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else if (isalnum(password[i]) == 0) {
            special = 1;
        }
    }

    int score = 0;
    if (length >= 8) {
        score += 1;
    }

    if (uppercase) {
        score += 1;
    }

    if (lowercase) {
        score += 1;
    }

    if (digit) {
        score += 1;
    }

    if (special) {
        score += 1;
    }

    if (score < 3) {
        printf("Weak\n");
    } else if (score >= 3 && score < 5) {
        printf("Moderate\n");
    } else {
        printf("Strong\n");
    }

    return 0;
}