//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 20

int isStrong(const char* password) {
    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    if (length < MAX_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        char c = password[i];

        if (isupper(c)) {
            uppercase++;
        } else if (islower(c)) {
            lowercase++;
        } else if (isdigit(c)) {
            digit++;
        } else {
            special++;
        }
    }

    if (uppercase == 0 || lowercase == 0 || digit == 0 || special == 0) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int strength;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    strength = isStrong(password);

    if (strength) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }

    return 0;
}