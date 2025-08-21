//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PASSWORD_LENGTH 128

typedef struct _PasswordStrength {
    int score;
    char feedback[MAX_PASSWORD_LENGTH];
} PasswordStrength;

int calculate_password_strength(char *password) {
    int length = strlen(password);
    int score = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_digit = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char character = password[i];

        if (character >= 'a' && character <= 'z') {
            has_lower = 1;
        } else if (character >= 'A' && character <= 'Z') {
            has_upper = 1;
        } else if (character >= '0' && character <= '9') {
            has_digit = 1;
        } else if (character >= '`' && character <= '~') {
            has_special = 1;
        }
    }

    score = 10 * has_upper + 10 * has_lower + 5 * has_digit + 5 * has_special;
    return score;
}

void generate_password_strength_feedback(PasswordStrength *strength) {
    strength->score = calculate_password_strength(strength->feedback);
    int length = strlen(strength->feedback);

    for (int i = 0; i < length; i++) {
        char character = strength->feedback[i];

        if (character >= 'a' && character <= 'z') {
            strength->feedback[i] = 'a';
        } else if (character >= 'A' && character <= 'Z') {
            strength->feedback[i] = 'A';
        } else if (character >= '0' && character <= '9') {
            strength->feedback[i] = '0';
        } else if (character >= '`' && character <= '~') {
            strength->feedback[i] = '*';
        }
    }
}

int main() {
    PasswordStrength strength;
    strength.score = 0;
    strength.feedback[0] = 'a';
    strength.feedback[1] = 'b';
    strength.feedback[2] = 'c';

    generate_password_strength_feedback(&strength);

    printf("Password strength: %d\n", strength.score);
    printf("Feedback: %s\n", strength.feedback);

    return 0;
}