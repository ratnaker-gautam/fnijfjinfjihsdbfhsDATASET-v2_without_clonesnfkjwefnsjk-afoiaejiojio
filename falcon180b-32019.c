//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: statistical
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH + 1] = "";
    int length = 0;
    int upper = 0;
    int lower = 0;
    int digit = 0;
    int special = 0;

    printf("Enter password: ");
    fgets(password, MAX_LENGTH + 1, stdin);
    length = strlen(password);

    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper++;
        } else if (islower(password[i])) {
            lower++;
        } else if (isdigit(password[i])) {
            digit++;
        } else if (ispunct(password[i])) {
            special++;
        }
    }

    int strength = 0;

    if (length >= 8) {
        strength++;
    }
    if (upper >= 1) {
        strength++;
    }
    if (lower >= 1) {
        strength++;
    }
    if (digit >= 1) {
        strength++;
    }
    if (special >= 1) {
        strength++;
    }

    switch (strength) {
        case 0:
            printf("Weak\n");
            break;
        case 1:
            printf("Medium\n");
            break;
        case 2:
            printf("Strong\n");
            break;
        case 3:
            printf("Very Strong\n");
            break;
        case 4:
            printf("Extremely Strong\n");
            break;
        default:
            printf("Invalid\n");
            break;
    }

    return 0;
}