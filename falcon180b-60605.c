//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define LENGTH 8

int main() {
    char password[LENGTH + 1];
    int i, j, length = 0, uppercase = 0, lowercase = 0, digit = 0, special = 0;

    printf("Enter password: ");
    fgets(password, LENGTH + 1, stdin);

    for (i = 0; password[i]!= '\0'; i++) {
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
        length++;
    }

    if (length < LENGTH) {
        printf("Password is too short.\n");
        exit(1);
    }

    if (!uppercase) {
        printf("Password must contain at least one uppercase letter.\n");
        exit(1);
    }

    if (!lowercase) {
        printf("Password must contain at least one lowercase letter.\n");
        exit(1);
    }

    if (!digit) {
        printf("Password must contain at least one digit.\n");
        exit(1);
    }

    if (!special) {
        printf("Password must contain at least one special character.\n");
        exit(1);
    }

    printf("Password is strong.\n");
    exit(0);
}