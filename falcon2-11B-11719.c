//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: standalone
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 8
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_DIGIT 1
#define MIN_SPECIAL 1
#define MIN_ALPHANUMERIC 2
#define MIN_ASCII 32
#define MIN_DISTINCT 2

int checkPasswordStrength(char password[]) {
    int strength = 0;
    
    // Check length
    if (strlen(password) < PASSWORD_LENGTH) {
        return 0;
    }
    
    // Check for uppercase
    int numUpper = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            numUpper++;
        }
    }
    if (numUpper < MIN_UPPERCASE) {
        return 0;
    }
    
    // Check for lowercase
    int numLower = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            numLower++;
        }
    }
    if (numLower < MIN_LOWERCASE) {
        return 0;
    }
    
    // Check for digit
    int numDigit = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            numDigit++;
        }
    }
    if (numDigit < MIN_DIGIT) {
        return 0;
    }
    
    // Check for special characters
    int numSpecial = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isalnum(password[i])) {
            numSpecial++;
        }
    }
    if (numSpecial < MIN_SPECIAL) {
        return 0;
    }
    
    // Check for alphanumeric
    int numAlphaNum = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isalnum(password[i])) {
            numAlphaNum++;
        }
    }
    if (numAlphaNum < MIN_ALPHANUMERIC) {
        return 0;
    }
    
    // Check for ascii
    int numAscii = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (isascii(password[i])) {
            numAscii++;
        }
    }
    if (numAscii < MIN_ASCII) {
        return 0;
    }
    
    // Check for distinct characters
    int distinct = 0;
    for (int i = 0; i < strlen(password); i++) {
        if (i == 0 || password[i]!= password[i-1]) {
            distinct++;
        }
    }
    if (distinct < MIN_DISTINCT) {
        return 0;
    }
    
    return strength;
}

int main() {
    char password[PASSWORD_LENGTH];
    printf("Enter your password: ");
    fgets(password, PASSWORD_LENGTH, stdin);
    
    int strength = checkPasswordStrength(password);
    
    if (strength == 0) {
        printf("Your password is weak.\n");
    } else {
        printf("Your password is strong with a strength of %d.\n", strength);
    }
    
    return 0;
}