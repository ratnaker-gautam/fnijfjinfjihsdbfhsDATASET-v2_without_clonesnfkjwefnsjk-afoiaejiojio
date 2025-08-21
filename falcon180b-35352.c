//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, num_uppercase, num_lowercase, num_digits, num_special;
    int i, j;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Count the number of uppercase letters
    num_uppercase = 0;
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            num_uppercase++;
        }
    }

    // Count the number of lowercase letters
    num_lowercase = 0;
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            num_lowercase++;
        }
    }

    // Count the number of digits
    num_digits = 0;
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        }
    }

    // Count the number of special characters
    num_special = 0;
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            num_special++;
        }
    }

    printf("Password strength: ");
    if (length <= 6) {
        printf("Weak\n");
    } else if (length <= 10 && num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1) {
        printf("Moderate\n");
    } else if (length >= 12 && num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_special >= 1) {
        printf("Strong\n");
    } else {
        printf("Good\n");
    }

    return 0;
}