//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define LENGTH 8
#define UPPER "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define LOWER "abcdefghijklmnopqrstuvwxyz"
#define NUMBER "0123456789"
#define SPECIAL "!@#$%^&*()_+-=[]{}|;:,.<>?/\\"

int main() {
    char password[LENGTH + 1];
    int strength = 0;

    srand(time(NULL));

    printf("Password Strength Checker\n");
    printf("------------------------\n");

    while (strength < 3) {
        for (int i = 0; i < LENGTH; i++) {
            int r = rand() % 4;

            if (r == 0) {
                password[i] = UPPER[rand() % strlen(UPPER)];
            } else if (r == 1) {
                password[i] = LOWER[rand() % strlen(LOWER)];
            } else if (r == 2) {
                password[i] = NUMBER[rand() % strlen(NUMBER)];
            } else {
                password[i] = SPECIAL[rand() % strlen(SPECIAL)];
            }
        }

        int has_upper = 0;
        int has_lower = 0;
        int has_number = 0;
        int has_special = 0;

        for (int i = 0; i < LENGTH; i++) {
            if (isupper(password[i])) {
                has_upper = 1;
            } else if (islower(password[i])) {
                has_lower = 1;
            } else if (isdigit(password[i])) {
                has_number = 1;
            } else {
                has_special = 1;
            }
        }

        if (has_upper && has_lower && has_number && has_special) {
            strength = 3;
        } else if (has_upper && has_lower && has_number) {
            strength = 2;
        } else if (has_upper && has_lower) {
            strength = 1;
        } else {
            for (int i = 0; i < LENGTH; i++) {
                password[i] = '\0';
            }
        }

        printf("Password: %s\n", password);
        printf("Strength: ");

        if (strength == 3) {
            printf("Very Strong\n");
        } else if (strength == 2) {
            printf("Strong\n");
        } else if (strength == 1) {
            printf("Weak\n");
        } else {
            printf("Very Weak\n");
        }

        printf("\n");
    }

    return 0;
}