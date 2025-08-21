//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define MIN_LENGTH 8
#define MAX_ATTEMPTS 3

int is_valid_password(char *password) {
    // check if password contains at least one uppercase letter
    if (!isupper(*password)) {
        return 0;
    }
    
    // check if password contains at least one lowercase letter
    if (!islower(*password)) {
        return 0;
    }
    
    // check if password contains at least one digit
    if (!isdigit(*password)) {
        return 0;
    }
    
    // check if password contains at least one special character
    if (!strchr("!@#$%^&*()", *password)) {
        return 0;
    }
    
    // check if password length is within the allowed range
    if (strlen(password) < MIN_LENGTH || strlen(password) > MAX_LENGTH) {
        return 0;
    }
    
    return 1;
}

int main() {
    char password[MAX_LENGTH];
    int attempts = 0;
    
    do {
        printf("Enter a password: ");
        fgets(password, MAX_LENGTH, stdin);
        
        // remove newline character from input
        password[strcspn(password, "\n")] = '\0';
        
        // check if password is valid
        if (is_valid_password(password)) {
            printf("Password is strong.\n");
        } else {
            printf("Password is weak.\n");
        }
        
        // limit the number of attempts
        attempts++;
        if (attempts == MAX_ATTEMPTS) {
            printf("Maximum number of attempts reached. Exiting program.\n");
            exit(1);
        }
    } while (1);
    
    return 0;
}