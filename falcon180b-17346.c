//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: recursive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 50

int checkPasswordStrength(char password[]);

int main() {
    char password[MAX_LENGTH];

    printf("Enter a password: ");
    scanf("%s", password);

    int strength = checkPasswordStrength(password);

    switch(strength) {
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
    }

    return 0;
}

int checkPasswordStrength(char password[]) {
    int length = strlen(password);

    if(length < 6) {
        return 0;
    }

    int hasUppercase = 0;
    int hasLowercase = 0;
    int hasDigit = 0;
    int hasSpecial = 0;

    for(int i = 0; i < length; i++) {
        if(isupper(password[i])) {
            hasUppercase = 1;
        }
        else if(islower(password[i])) {
            hasLowercase = 1;
        }
        else if(isdigit(password[i])) {
            hasDigit = 1;
        }
        else if(ispunct(password[i])) {
            hasSpecial = 1;
        }
    }

    if(hasUppercase && hasLowercase && hasDigit && hasSpecial) {
        return 4;
    }
    else if(hasUppercase && hasLowercase && hasDigit) {
        return 3;
    }
    else if(hasUppercase && hasLowercase && hasSpecial) {
        return 3;
    }
    else if(hasUppercase && hasDigit && hasSpecial) {
        return 3;
    }
    else if(hasLowercase && hasDigit && hasSpecial) {
        return 3;
    }
    else if(hasUppercase && hasLowercase) {
        return 2;
    }
    else if(hasUppercase && hasDigit) {
        return 2;
    }
    else if(hasLowercase && hasDigit) {
        return 2;
    }
    else if(hasUppercase && hasSpecial) {
        return 2;
    }
    else if(hasLowercase && hasSpecial) {
        return 2;
    }
    else if(hasDigit && hasSpecial) {
        return 2;
    }
    else {
        return 1;
    }
}