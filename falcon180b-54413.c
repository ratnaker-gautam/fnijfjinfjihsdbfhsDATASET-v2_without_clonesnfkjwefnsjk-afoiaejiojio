//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 64

int check_password_strength(char* password);

int main() {
    char password[MAX_LENGTH];

    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);

    int strength = check_password_strength(password);

    switch (strength) {
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}

int check_password_strength(char* password) {
    int length = strlen(password);

    if (length < MIN_LENGTH) {
        return 0;
    }

    int has_upper = 0;
    int has_lower = 0;
    int has_number = 0;
    int has_special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                has_upper = 1;
            } else {
                has_lower = 1;
            }
        } else if (isdigit(c)) {
            has_number = 1;
        } else {
            has_special = 1;
        }
    }

    if (has_upper && has_lower && has_number && has_special) {
        return 3;
    } else if (has_upper && has_lower && has_number) {
        return 2;
    } else if (has_upper && has_lower) {
        return 1;
    } else {
        return 0;
    }
}