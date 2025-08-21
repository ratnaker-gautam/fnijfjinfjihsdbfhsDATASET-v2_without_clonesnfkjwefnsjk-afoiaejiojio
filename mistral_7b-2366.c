//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define WEAK 0
#define MEDIUM 1
#define STRONG 2
#define CRITICAL 3

int check_password_strength(char *password);
void print_strength(int strength);

int main() {
    char password[MIN_LENGTH + 1];
    int strength;

    printf("Enter your post-apocalyptic password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    strength = check_password_strength(password);
    print_strength(strength);

    return 0;
}

int check_password_strength(char *password) {
    int length = strlen(password);
    int has_digit = 0;
    int has_upper = 0;
    int has_lower = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_digit = 1;
        }
        if (isupper(password[i])) {
            has_upper = 1;
        }
        if (islower(password[i])) {
            has_lower = 1;
        }
        if (!isalnum(password[i])) {
            has_special = 1;
        }
    }

    if (length < MIN_LENGTH) {
        return WEAK;
    }

    if (has_digit && has_upper && has_lower && has_special) {
        return CRITICAL;
    }

    if (has_digit && has_upper && (has_lower || has_special)) {
        return STRONG;
    }

    if (has_digit || has_upper || has_lower || has_special) {
        return MEDIUM;
    }

    return WEAK;
}

void print_strength(int strength) {
    switch (strength) {
        case WEAK:
            printf("Your password is weak.\n");
            break;
        case MEDIUM:
            printf("Your password is medium.\n");
            break;
        case STRONG:
            printf("Your password is strong.\n");
            break;
        case CRITICAL:
            printf("Your password is critically strong!\n");
            break;
        default:
            printf("Invalid strength level.\n");
            break;
    }
}