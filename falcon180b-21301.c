//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 8
#define MAX_ATTEMPTS 3

int main() {
    char password[MAX_LENGTH];
    int length = 0;
    int attempts = 0;

    srand(time(NULL));
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    if (length < MIN_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_LENGTH);
        return 1;
    }

    while (attempts < MAX_ATTEMPTS) {
        int has_uppercase = 0;
        int has_lowercase = 0;
        int has_number = 0;
        int has_special = 0;

        for (int i = 0; i < length; i++) {
            char c = password[i];

            if (isupper(c)) {
                has_uppercase = 1;
            } else if (islower(c)) {
                has_lowercase = 1;
            } else if (isdigit(c)) {
                has_number = 1;
            } else {
                has_special = 1;
            }
        }

        if (has_uppercase && has_lowercase && has_number && has_special) {
            printf("Password is strong.\n");
            break;
        } else {
            printf("Password is weak. Please try again.\n");
            attempts++;
        }
    }

    return 0;
}