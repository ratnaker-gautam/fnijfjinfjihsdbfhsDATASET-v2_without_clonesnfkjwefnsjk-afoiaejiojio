//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, i;
    printf("Enter a password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    //Check for minimum length
    if(length < 8) {
        printf("My dear Watson, your password is too short.\n");
        return 0;
    }

    //Check for special characters
    int has_special_char = 0;
    for(i=0; i<length; i++) {
        if(!isalnum(password[i])) {
            has_special_char = 1;
            break;
        }
    }
    if(!has_special_char) {
        printf("Ah, Mr. Holmes, your password lacks complexity.\n");
        return 0;
    }

    //Check for uppercase letters
    int has_uppercase = 0;
    for(i=0; i<length; i++) {
        if(isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }
    if(!has_uppercase) {
        printf("Elementary, my dear Watson, your password needs an uppercase letter.\n");
        return 0;
    }

    //Check for lowercase letters
    int has_lowercase = 0;
    for(i=0; i<length; i++) {
        if(islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }
    if(!has_lowercase) {
        printf("I must say, Watson, your password requires a lowercase letter.\n");
        return 0;
    }

    //Check for digits
    int has_digit = 0;
    for(i=0; i<length; i++) {
        if(isdigit(password[i])) {
            has_digit = 1;
            break;
        }
    }
    if(!has_digit) {
        printf("My dear Watson, your password is missing a digit.\n");
        return 0;
    }

    printf("Well done, Watson! Your password is strong enough to confound even Moriarty.\n");
    return 0;
}