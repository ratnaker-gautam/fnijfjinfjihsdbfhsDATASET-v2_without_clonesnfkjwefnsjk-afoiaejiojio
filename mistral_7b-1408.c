//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define WEAK_THRESHOLD 3

void print_strength(int strength) {
    switch (strength) {
        case 0: printf("Weak\n"); break;
        case 1: printf("Medium\n"); break;
        case 2: printf("Strong\n"); break;
        case 3: printf("Very Strong\n"); break;
        default: printf("Invalid strength level\n");
    }
}

int check_password_length(const char *password) {
    size_t len = strlen(password);
    return len >= MIN_LENGTH ? 1 : 0;
}

int check_password_complexity(const char *password) {
    size_t len = strlen(password);
    int uppercase = 0, lowercase = 0, digit = 0, special_char = 0;

    for (size_t i = 0; i < len; i++) {
        if (isdigit(password[i])) digit++;
        if (isalpha(password[i])) {
            if (islower(password[i])) lowercase++;
            else uppercase++;
        }
        if (!isalnum(password[i])) special_char++;
    }

    return (uppercase > WEAK_THRESHOLD ||
            lowercase > WEAK_THRESHOLD ||
            digit > WEAK_THRESHOLD ||
            special_char > 0) ? 1 : 0;
}

int main() {
    char password[MIN_LENGTH + 1];
    int strength;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    if (strlen(password) > MIN_LENGTH) {
        strength = check_password_complexity(password);
        print_strength(strength);
    } else {
        printf("Password too short\n");
    }

    return 0;
}