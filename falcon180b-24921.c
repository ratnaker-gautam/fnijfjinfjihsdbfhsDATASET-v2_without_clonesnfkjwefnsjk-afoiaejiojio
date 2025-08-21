//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password should be at least 8 characters long.\n");
        return 1;
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (!isalnum(c) &&!isspace(c)) {
            has_special = 1;
        }
    }

    int score = 0;

    if (has_uppercase) {
        score += 1;
    }

    if (has_lowercase) {
        score += 1;
    }

    if (has_digit) {
        score += 1;
    }

    if (has_special) {
        score += 1;
    }

    if (score == 0) {
        printf("Password should contain at least one uppercase letter, one lowercase letter, one digit, and one special character.\n");
        return 1;
    }

    switch (score) {
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Fair\n");
            break;
        case 3:
            printf("Good\n");
            break;
        case 4:
            printf("Strong\n");
            break;
        default:
            printf("Very strong\n");
            break;
    }

    return 0;
}