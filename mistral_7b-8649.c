//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MIN_LENGTH 8
#define WEAK 0
#define MODERATE 1
#define STRONG 2

bool contains_vowels(char c) {
    return (strchr("aeiouAEIOU", c) != NULL);
}

bool has_digits(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return true;
        }
    }
    return false;
}

int password_strength(char *password) {
    int length = strlen(password);

    if (length < MIN_LENGTH) {
        return WEAK;
    }

    int num_digits = 0;
    int num_vowels = 0;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        }
        if (contains_vowels(password[i])) {
            num_vowels++;
        }
    }

    if (num_digits > 0 && num_vowels > 0) {
        return MODERATE;
    }

    if (num_digits > 0 || num_vowels > 2) {
        return STRONG;
    }

    return WEAK;
}

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    int strength = password_strength(password);

    switch (strength) {
        case WEAK:
            printf("Your password is weak.\n");
            break;
        case MODERATE:
            printf("Your password is moderate.\n");
            break;
        case STRONG:
            printf("Your password is strong.\n");
            break;
        default:
            printf("An error occurred.\n");
            break;
    }

    return 0;
}