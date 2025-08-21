//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>

#define MAX_PASS_LEN 255

int main() {

    char pass[MAX_PASS_LEN];
    int pass_len = 0;

    printf("Enter your password: ");
    getline(pass, MAX_PASS_LEN, stdin);
    pass_len = strlen(pass);

    int strength = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_number = 0;
    int has_symbol = 0;

    if (pass_len >= 8) {
        strength++;
    }

    for (int i = 0; i < pass_len; i++) {
        if (isupper(pass[i])) {
            has_upper = 1;
        } else if (islower(pass[i])) {
            has_lower = 1;
        } else if (isdigit(pass[i])) {
            has_number = 1;
        } else if (ispunct(pass[i])) {
            has_symbol = 1;
        }
    }

    int overall_strength = strength + has_upper + has_lower + has_number + has_symbol;

    switch (overall_strength) {
        case 5:
            printf("Your password is very strong.\n");
            break;
        case 4:
            printf("Your password is strong.\n");
            break;
        case 3:
            printf("Your password is moderately strong.\n");
            break;
        case 2:
            printf("Your password is weak.\n");
            break;
        case 1:
            printf("Your password is very weak.\n");
            break;
        default:
            printf("Error.\n");
            break;
    }

    return 0;
}