//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 64

int main() {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special_char = 0;

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            number = 1;
        } else if (!isalnum(password[i])) {
            special_char = 1;
        }
    }

    int strength = 0;

    if (length >= 8) {
        strength++;
    }

    if (uppercase && lowercase) {
        strength++;
    } else if (uppercase || lowercase) {
        strength++;
    }

    if (number) {
        strength++;
    }

    if (special_char) {
        strength++;
    }

    printf("Password strength: ");

    switch (strength) {
        case 0:
            printf("Very Weak\n");
            break;
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very Strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}