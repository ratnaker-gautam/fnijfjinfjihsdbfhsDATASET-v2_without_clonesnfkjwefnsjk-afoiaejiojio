//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define WEAK_POINTS 3

int password_strength(char *password) {
    int length = strlen(password);
    int upper = 0, lower = 0, digit = 0, special = 0;

    for (int i = 0; password[i]; i++) {
        if (isalpha(password[i])) {
            lower++;
            if (isupper(password[i]))
                upper++;
        } else if (isdigit(password[i]))
            digit++;
        else
            special++;
    }

    int strength = (upper > 0 ? 1 : 0)
                 + (lower > 0 ? 1 : 0)
                 + (digit > 0 ? 1 : 0)
                 + (special > 0 ? 1 : 0);

    return length > MIN_LENGTH && strength >= WEAK_POINTS ? 1 : 0;
}

int main() {
    char password[128];

    printf("Welcome, traveler. Please enter your password to access The Oracle:\n");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    int is_strong = password_strength(password);

    if (is_strong)
        printf("Your password is strong enough.\n");
    else {
        printf("Your password is weak.\n");
        printf("It must be at least %d characters long and contain a minimum of %d weak points:\n", MIN_LENGTH, WEAK_POINTS);
        printf("- At least one uppercase letter.\n");
        printf("- At least one lowercase letter.\n");
        printf("- At least one digit.\n");
        printf("- At least one special character.\n");
    }

    return 0;
}