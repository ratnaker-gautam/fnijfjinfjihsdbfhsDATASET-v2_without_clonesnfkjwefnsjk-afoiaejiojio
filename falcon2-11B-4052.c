//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: secure
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

int main() {
    // Defining password strength variables
    char* password = "12345678";
    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;
    int complex = 0;

    // Check password length
    if(length < 8) {
        printf("Your password is too short. It should be at least 8 characters long.\n");
        return 1;
    }

    // Check for uppercase letters
    for(int i = 0; i < length; i++) {
        if(isupper(password[i])) {
            uppercase++;
        }
    }
    if(uppercase < 1) {
        printf("Your password does not contain any uppercase letters.\n");
        return 1;
    }

    // Check for lowercase letters
    for(int i = 0; i < length; i++) {
        if(islower(password[i])) {
            lowercase++;
        }
    }
    if(lowercase < 1) {
        printf("Your password does not contain any lowercase letters.\n");
        return 1;
    }

    // Check for digits
    for(int i = 0; i < length; i++) {
        if(isdigit(password[i])) {
            digit++;
        }
    }
    if(digit < 1) {
        printf("Your password does not contain any digits.\n");
        return 1;
    }

    // Check for special characters
    for(int i = 0; i < length; i++) {
        if(isalnum(password[i]) == false) {
            special++;
        }
    }
    if(special < 1) {
        printf("Your password does not contain any special characters.\n");
        return 1;
    }

    // Check for complex characters
    for(int i = 0; i < length; i++) {
        if(password[i] == '-' || password[i] == '_' || password[i] == '!') {
            complex++;
        }
    }
    if(complex < 1) {
        printf("Your password does not contain any complex characters.\n");
        return 1;
    }

    // Check for all password strength requirements
    if(uppercase < 1 || lowercase < 1 || digit < 1 || special < 1 || complex < 1) {
        printf("Your password does not meet the strength requirements.\n");
        return 1;
    }

    // Password strength check succeeded
    printf("Your password is strong.\n");

    return 0;
}