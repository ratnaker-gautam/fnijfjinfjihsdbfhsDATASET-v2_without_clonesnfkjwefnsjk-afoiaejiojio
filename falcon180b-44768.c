//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;
    int upper_case_count = 0;
    int lower_case_count = 0;
    int digit_count = 0;
    int special_char_count = 0;

    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                upper_case_count++;
            } else {
                lower_case_count++;
            }
        } else if (isdigit(c)) {
            digit_count++;
        } else {
            special_char_count++;
        }
    }

    int score = 0;

    if (length >= 8) {
        score += 1;
    }

    if (upper_case_count > 0) {
        score += 1;
    }

    if (lower_case_count > 0) {
        score += 1;
    }

    if (digit_count > 0) {
        score += 1;
    }

    if (special_char_count > 0) {
        score += 1;
    }

    if (score <= 3) {
        printf("Weak password.\n");
    } else {
        printf("Strong password.\n");
    }

    return 0;
}