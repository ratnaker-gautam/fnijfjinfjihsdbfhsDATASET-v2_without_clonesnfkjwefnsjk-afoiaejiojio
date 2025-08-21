//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: mathematical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length, i;
    double complexity_score = 0.0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (length < 8) {
        printf("Password is too short (minimum length is 8 characters)\n");
        return 1;
    }

    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            printf("Password contains invalid characters\n");
            return 1;
        }
    }

    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special = 0;

    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else {
            has_special = 1;
        }
    }

    complexity_score += (double)length / 8.0;
    complexity_score += (double)has_uppercase / 4.0;
    complexity_score += (double)has_lowercase / 4.0;
    complexity_score += (double)has_number / 4.0;
    complexity_score += (double)has_special / 4.0;

    printf("Password strength: %.2f/10\n", complexity_score);

    return 0;
}