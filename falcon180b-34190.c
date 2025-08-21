//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int complexity = 0;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short. Must be at least 8 characters.\n");
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                has_uppercase = 1;
            } else if (islower(password[i])) {
                has_lowercase = 1;
            }
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special_char) {
        complexity = 4;
    } else if (has_uppercase && has_lowercase && has_number) {
        complexity = 3;
    } else if (has_uppercase && has_lowercase && has_special_char) {
        complexity = 3;
    } else if (has_uppercase && has_number && has_special_char) {
        complexity = 3;
    } else if (has_lowercase && has_number && has_special_char) {
        complexity = 3;
    } else {
        complexity = 2;
    }

    printf("Password strength: ");
    switch (complexity) {
        case 4:
            printf("Very Strong\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 2:
            printf("Weak\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}