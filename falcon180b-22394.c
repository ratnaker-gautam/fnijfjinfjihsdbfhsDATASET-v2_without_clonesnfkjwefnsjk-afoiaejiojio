//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, i;
    int has_uppercase = 0, has_lowercase = 0, has_digit = 0, has_special = 0;

    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check for digits
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
            break;
        }
    }

    // Check for special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special = 1;
            break;
        }
    }

    int score = 0;
    if (length >= 8) {
        score += 1;
    }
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
        printf("Weak\n");
    } else if (score == 1) {
        printf("Fair\n");
    } else if (score == 2) {
        printf("Good\n");
    } else {
        printf("Strong\n");
    }

    return 0;
}