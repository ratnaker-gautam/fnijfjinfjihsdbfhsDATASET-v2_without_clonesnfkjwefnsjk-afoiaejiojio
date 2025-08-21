//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define LENGTH 8

int main() {
    char password[LENGTH];
    int score = 0;
    int i;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;

    srand(time(0));

    // Generate a random password
    for (i = 0; i < LENGTH; i++) {
        int random_char = rand() % 94 + 33;
        password[i] = random_char;
    }

    // Check for uppercase letters
    for (i = 0; i < LENGTH; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (i = 0; i < LENGTH; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }

    // Check for digits
    for (i = 0; i < LENGTH; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
            break;
        }
    }

    // Check for special characters
    for (i = 0; i < LENGTH; i++) {
        if (!isalnum(password[i])) {
            has_special = 1;
            break;
        }
    }

    // Calculate the password strength score
    if (has_uppercase && has_lowercase && has_digit && has_special) {
        score = 4;
    } else if (has_uppercase && has_lowercase && has_digit) {
        score = 3;
    } else if (has_uppercase && has_lowercase) {
        score = 2;
    } else if (has_uppercase || has_lowercase || has_digit || has_special) {
        score = 1;
    }

    // Print the password strength score
    printf("Password strength score: ");
    switch (score) {
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very strong\n");
            break;
        default:
            printf("Invalid score\n");
            break;
    }

    return 0;
}