//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: authentic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32
#define MIN_NUM_DIGITS 1
#define MIN_NUM_UPPER 1
#define MIN_NUM_LOWER 1
#define MIN_NUM_SPECIAL 1

int password_strength(char *password) {
    int length = strlen(password);
    int num_digits = 0;
    int num_upper = 0;
    int num_lower = 0;
    int num_special = 0;

    if (length < MIN_PASSWORD_LENGTH || length > MAX_PASSWORD_LENGTH) {
        return 0;
    }

    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        } else if (isupper(password[i])) {
            num_upper++;
        } else if (islower(password[i])) {
            num_lower++;
        } else if (isalnum(password[i])) {
            num_special++;
        }
    }

    if (num_digits < MIN_NUM_DIGITS || num_upper < MIN_NUM_UPPER || num_lower < MIN_NUM_LOWER || num_special < MIN_NUM_SPECIAL) {
        return 0;
    }

    return 1;
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);

    if (password_strength(password)) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }

    return 0;
}