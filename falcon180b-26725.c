//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH + 1];
    int length = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            has_lowercase = 1;
        } else if (isupper(c)) {
            has_uppercase = 1;
        } else if (isdigit(c)) {
            has_number = 1;
        } else if (!isalnum(c)) {
            has_special = 1;
        }
    }

    int score = 0;

    if (length >= 12) {
        score += 1;
    } else if (length >= 8) {
        score += 2;
    } else {
        score -= 1;
    }

    if (has_uppercase) {
        score += 1;
    }

    if (has_lowercase) {
        score += 1;
    }

    if (has_number) {
        score += 1;
    }

    if (has_special) {
        score += 1;
    }

    printf("Password Strength: ");

    if (score < 0) {
        printf("Very Weak\n");
    } else if (score == 0) {
        printf("Weak\n");
    } else if (score == 1) {
        printf("Fair\n");
    } else if (score == 2) {
        printf("Good\n");
    } else if (score == 3) {
        printf("Strong\n");
    } else {
        printf("Very Strong\n");
    }

    return 0;
}