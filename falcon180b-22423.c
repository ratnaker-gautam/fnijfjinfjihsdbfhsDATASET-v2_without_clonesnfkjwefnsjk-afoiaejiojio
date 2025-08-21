//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 64
#define MIN_PASSWORD_LENGTH 8
#define MIN_LOWER_CASES 1
#define MIN_UPPER_CASES 1
#define MIN_DIGITS 1
#define MIN_SPECIAL_CHARS 1

int check_password_strength(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    int strength = check_password_strength(password);

    switch (strength) {
        case 0:
            printf("Weak\n");
            break;
        case 1:
            printf("Moderate\n");
            break;
        case 2:
            printf("Strong\n");
            break;
        case 3:
            printf("Very Strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}

int check_password_strength(char *password) {
    int length = strlen(password);

    if (length < MIN_PASSWORD_LENGTH) {
        return -1;
    }

    int lower_cases = 0;
    int upper_cases = 0;
    int digits = 0;
    int special_chars = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                upper_cases++;
            } else {
                lower_cases++;
            }
        } else if (isdigit(c)) {
            digits++;
        } else {
            special_chars++;
        }
    }

    if (lower_cases < MIN_LOWER_CASES || upper_cases < MIN_UPPER_CASES || digits < MIN_DIGITS || special_chars < MIN_SPECIAL_CHARS) {
        return 0;
    }

    return 3;
}