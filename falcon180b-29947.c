//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: detailed
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int is_valid_password(char *password);
int is_strong_password(char *password);

int main() {
    char password[MAX_LENGTH];
    int length;

    printf("Enter your password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    if(is_valid_password(password)) {
        printf("Password is valid.\n");
        if(is_strong_password(password)) {
            printf("Password is strong.\n");
        } else {
            printf("Password is weak.\n");
        }
    } else {
        printf("Password is invalid.\n");
    }

    return 0;
}

int is_valid_password(char *password) {
    int i;
    for(i = 0; i < strlen(password); i++) {
        if(!isalpha(password[i])) {
            return 0;
        }
    }
    return 1;
}

int is_strong_password(char *password) {
    int i, j, has_uppercase = 0, has_lowercase = 0, has_number = 0, has_special_char = 0;
    for(i = 0; i < strlen(password); i++) {
        if(isupper(password[i])) {
            has_uppercase = 1;
        } else if(islower(password[i])) {
            has_lowercase = 1;
        } else if(isdigit(password[i])) {
            has_number = 1;
        } else if(ispunct(password[i])) {
            has_special_char = 1;
        }
    }
    if(has_uppercase && has_lowercase && has_number && has_special_char) {
        return 1;
    } else {
        return 0;
    }
}