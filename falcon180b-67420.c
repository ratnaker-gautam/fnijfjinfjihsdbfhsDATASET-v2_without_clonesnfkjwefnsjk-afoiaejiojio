//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length;
    bool has_uppercase = false, has_lowercase = false, has_number = false, has_special = false;
    int score = 0;

    printf("Enter Password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);

    if(length < 8) {
        printf("Password is too short.\n");
        exit(0);
    }

    for(int i = 0; i < length; i++) {
        if(isalpha(password[i])) {
            if(isupper(password[i])) {
                has_uppercase = true;
            } else {
                has_lowercase = true;
            }
        } else if(isdigit(password[i])) {
            has_number = true;
        } else if(isalnum(password[i])) {
            has_special = true;
        }
    }

    if(has_uppercase && has_lowercase && has_number && has_special) {
        printf("Password is strong.\n");
        score = 4;
    } else if(has_uppercase && has_lowercase && has_number) {
        printf("Password is good.\n");
        score = 3;
    } else if(has_uppercase && has_lowercase) {
        printf("Password is fair.\n");
        score = 2;
    } else if(has_number) {
        printf("Password is weak.\n");
        score = 1;
    } else {
        printf("Password is very weak.\n");
        score = 0;
    }

    return score;
}