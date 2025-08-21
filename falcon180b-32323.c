//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MAX_LENGTH 1024

int main() {
    char password[MAX_LENGTH];
    int length = 0;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                uppercase = 1;
            } else {
                lowercase = 1;
            }
        } else if (isdigit(c)) {
            digit = 1;
        } else if (!isalnum(c)) {
            special = 1;
        }
    }

    int strength = 0;
    if (length >= 8) {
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

    printf("Password strength: ");
    for (int i = 0; i < strength; i++) {
        printf("*");
    }
    printf("\n");

    return 0;
}