//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: complex
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LEN 256

typedef struct PasswordStrength {
    int min_length;
    int max_length;
    int has_upper_case;
    int has_lower_case;
    int has_numerics;
    int has_symbols;
    int overall_strength;
} PasswordStrength;

int calculate_strength(char *password) {
    PasswordStrength strength = {0, MAX_PASS_LEN, 0, 0, 0, 0, 0};

    if (strlen(password) >= strength.min_length) {
        strength.overall_strength++;
    }

    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            strength.has_upper_case = 1;
        } else if (islower(password[i])) {
            strength.has_lower_case = 1;
        } else if (isdigit(password[i])) {
            strength.has_numerics = 1;
        } else if (ispunct(password[i])) {
            strength.has_symbols = 1;
        }
    }

    strength.overall_strength += strength.has_upper_case + strength.has_lower_case + strength.has_numerics + strength.has_symbols;

    return strength.overall_strength;
}

int main() {
    char password[MAX_PASS_LEN];

    printf("Enter your password: ");
    fgets(password, MAX_PASS_LEN, stdin);

    int strength = calculate_strength(password);

    switch (strength) {
        case 0:
            printf("Your password is very weak.\n");
            break;
        case 1:
            printf("Your password is weak.\n");
            break;
        case 2:
            printf("Your password is moderate.\n");
            break;
        case 3:
            printf("Your password is strong.\n");
            break;
        case 4:
            printf("Your password is very strong.\n");
            break;
    }

    return 0;
}