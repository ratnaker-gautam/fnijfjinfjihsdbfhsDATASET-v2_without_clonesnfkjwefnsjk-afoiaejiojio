//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: modular
#include <stdio.h>
#include <ctype.h>

// Function to check the strength of a password
int strength_checker(char password[]) {
    int i, strength = 0;

    // Check if the password contains at least one digit
    for(i=0; i<8; i++) {
        if(isdigit(password[i])) {
            strength++;
        }
    }

    // Check if the password contains at least one uppercase letter
    for(i=0; i<8; i++) {
        if(isupper(password[i])) {
            strength++;
        }
    }

    // Check if the password contains at least one lowercase letter
    for(i=0; i<8; i++) {
        if(islower(password[i])) {
            strength++;
        }
    }

    // Check if the password contains at least one special character
    for(i=0; i<8; i++) {
        if(!isalnum(password[i])) {
            strength++;
        }
    }

    // If all conditions are met, the password is valid
    if(strength == 4) {
        return 0;
    }

    // Otherwise, the password is not valid
    return 1;
}

int main() {
    char password[8];

    // Get the password from the user
    printf("Enter a password: ");
    fgets(password, 8, stdin);

    // Check the strength of the password
    if(strength_checker(password)) {
        printf("Weak password.\n");
    } else {
        printf("Strong password.\n");
    }

    return 0;
}