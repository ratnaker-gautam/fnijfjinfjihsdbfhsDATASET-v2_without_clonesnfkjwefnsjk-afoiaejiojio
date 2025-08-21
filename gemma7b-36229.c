//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PASS_LEN 255

typedef struct PassStrength {
    int min_length;
    int max_length;
    int num_symbols;
    int num_numbers;
    int num_letters;
    int complexity;
} PassStrength;

int main() {
    char password[MAX_PASS_LEN];
    PassStrength ps = {
        .min_length = 8,
        .max_length = 16,
        .num_symbols = 1,
        .num_numbers = 2,
        .num_letters = 3,
        .complexity = 4
    };

    printf("Enter your password: ");
    fgets(password, MAX_PASS_LEN, stdin);

    int strength = check_password_strength(password, ps);

    switch (strength) {
        case 0:
            printf("Password is too weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is good.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
        default:
            printf("Error.\n");
    }

    return 0;
}

int check_password_strength(char *password, PassStrength ps) {
    int length = strlen(password);

    if (length < ps.min_length || length > ps.max_length) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (!isalpha(password[i]) && !isdigit(password[i]) && !ispunct(password[i])) {
            return 0;
        }
    }

    if (ps.num_symbols && !strchr(password, "$")) {
        return 0;
    }

    if (ps.num_numbers && !strchr(password, "0") && !strchr(password, "9")) {
        return 0;
    }

    if (ps.num_letters && !strchr(password, 'a') && !strchr(password, 'z')) {
        return 0;
    }

    return ps.complexity;
}