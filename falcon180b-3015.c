//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: expert-level
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_PASSWORD_LENGTH 50

int isPasswordValid(char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    int passwordStrength = isPasswordValid(password);
    switch(passwordStrength) {
        case 0:
            printf("Password is too weak.\n");
            break;
        case 1:
            printf("Password is weak.\n");
            break;
        case 2:
            printf("Password is good.\n");
            break;
        case 3:
            printf("Password is strong.\n");
            break;
        case 4:
            printf("Password is very strong.\n");
            break;
    }
    return 0;
}

int isPasswordValid(char *password) {
    int length = strlen(password);
    if(length < 8) {
        return 0;
    }
    int hasUppercase = 0;
    int hasLowercase = 0;
    int hasNumber = 0;
    int hasSpecialChar = 0;
    for(int i=0; i<length; i++) {
        if(isupper(password[i])) {
            hasUppercase = 1;
        }
        else if(islower(password[i])) {
            hasLowercase = 1;
        }
        else if(isdigit(password[i])) {
            hasNumber = 1;
        }
        else {
            hasSpecialChar = 1;
        }
    }
    int score = 0;
    if(hasUppercase) {
        score++;
    }
    if(hasLowercase) {
        score++;
    }
    if(hasNumber) {
        score++;
    }
    if(hasSpecialChar) {
        score++;
    }
    if(score >= 4) {
        return 4;
    }
    else if(score >= 3) {
        return 3;
    }
    else if(score >= 2) {
        return 2;
    }
    else {
        return 1;
    }
}