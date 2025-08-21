//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, uppercase, lowercase, digit, special;
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);
    uppercase = 0;
    lowercase = 0;
    digit = 0;
    special = 0;
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
        } else if (islower(password[i])) {
            lowercase = 1;
        } else if (isdigit(password[i])) {
            digit = 1;
        } else if (isalnum(password[i])) {
            special = 1;
        }
    }
    int strength = 0;
    if (length > 7) {
        strength++;
    }
    if (uppercase) {
        strength++;
    }
    if (lowercase) {
        strength++;
    }
    if (digit) {
        strength++;
    }
    if (special) {
        strength++;
    }
    if (strength == 0) {
        printf("Password is too weak.\n");
    } else if (strength == 1) {
        printf("Password is weak.\n");
    } else if (strength == 2) {
        printf("Password is moderate.\n");
    } else {
        printf("Password is strong.\n");
    }
    return 0;
}