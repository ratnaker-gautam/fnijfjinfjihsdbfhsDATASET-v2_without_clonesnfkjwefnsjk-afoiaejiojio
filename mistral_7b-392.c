//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>

#define MIN_LENGTH 8

typedef enum { LOWER, UPPER, DIGIT, SPECIAL } CharacterType;

int password_strength(const char *password) {
    int length = strlen(password);
    int lower_count = 0, upper_count = 0, digit_count = 0, special_count = 0;
    int total_strength = 0;

    for (int i = 0; password[i] != '\0'; ++i) {
        if (isalpha(password[i])) {
            if (islower(password[i])) ++lower_count;
            else ++upper_count;
        } else if (isdigit(password[i])) ++digit_count;
        else if (strchr("!@#$%^&*()-_+=[]{};:,.<>/?`~", password[i])) ++special_count;
    }

    total_strength += length;
    total_strength += lower_count * 1;
    total_strength += upper_count * 1.5;
    total_strength += digit_count * 2;
    total_strength += special_count * 3;

    if (length < MIN_LENGTH) total_strength -= (length - MIN_LENGTH) * 5;

    return total_strength;
}

int main() {
    char password[1024];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    int strength = password_strength(password);
    printf("Your password has a strength of %d.\n", strength);

    if (strength >= 50) {
        printf("Your password is very strong.\n");
    } else if (strength >= 30) {
        printf("Your password is somewhat strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}