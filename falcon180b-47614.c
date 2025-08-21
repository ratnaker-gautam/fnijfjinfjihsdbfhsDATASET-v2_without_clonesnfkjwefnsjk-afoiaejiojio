//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: distributed
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>
#include<time.h>

#define MAX_LENGTH 100 // Maximum length of password

int main() {
    char password[MAX_LENGTH];
    int length, i;
    int uppercase = 0, lowercase = 0, number = 0, special = 0;
    float strength;
    srand(time(NULL)); // Seed for random number generator

    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    // Check for uppercase letters
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            uppercase = 1;
            break;
        }
    }

    // Check for lowercase letters
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
            break;
        }
    }

    // Check for numbers
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            number = 1;
            break;
        }
    }

    // Check for special characters
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special = 1;
            break;
        }
    }

    // Calculate password strength
    strength = (float)length / (float)MAX_LENGTH;
    strength += uppercase;
    strength += lowercase;
    strength += number;
    strength += special;
    strength /= 4.0;

    printf("Password strength: %.2f\n", strength);

    return 0;
}