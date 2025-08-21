//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: scientific
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 20

int main() {
    char password[MAX_LENGTH];
    int score = 0;
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);

    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isalpha(password[i])) {
            if (isupper(password[i])) {
                uppercase = 1;
            } else {
                lowercase = 1;
            }
        } else if (isdigit(password[i])) {
            digit = 1;
        } else {
            special = 1;
        }
    }

    if (length >= 8) {
        score++;
    }

    if (uppercase) {
        score++;
    }

    if (lowercase) {
        score++;
    }

    if (digit) {
        score++;
    }

    if (special) {
        score++;
    }

    if (score >= 3) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}