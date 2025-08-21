//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: enthusiastic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0';

    int strength = 0;
    int upper = 0, lower = 0, digit = 0, special = 0;

    for (int i = 0; i < strlen(password); i++) {
        char c = password[i];
        if (isupper(c)) {
            upper++;
        } else if (islower(c)) {
            lower++;
        } else if (isdigit(c)) {
            digit++;
        } else if (isalnum(c) == 0) {
            special++;
        }
    }

    if (upper > 0 && lower > 0 && digit > 0 && special > 0) {
        strength = 5;
    } else if (upper > 0 && lower > 0 && digit > 0 && special == 0) {
        strength = 4;
    } else if (upper > 0 && lower > 0 && digit == 0 && special > 0) {
        strength = 3;
    } else if (upper > 0 && lower == 0 && digit > 0 && special > 0) {
        strength = 2;
    } else if (upper > 0 && lower == 0 && digit > 0 && special == 0) {
        strength = 1;
    } else if (upper == 0 && lower > 0 && digit > 0 && special > 0) {
        strength = 0;
    } else if (upper == 0 && lower > 0 && digit > 0 && special == 0) {
        strength = -1;
    } else if (upper == 0 && lower == 0 && digit > 0 && special > 0) {
        strength = -2;
    } else if (upper == 0 && lower == 0 && digit > 0 && special == 0) {
        strength = -3;
    } else if (upper == 0 && lower == 0 && digit == 0 && special > 0) {
        strength = -4;
    } else if (upper == 0 && lower == 0 && digit == 0 && special == 0) {
        strength = -5;
    } else if (upper == 0 && lower == 0 && digit == 0 && special == 0) {
        strength = 0;
    }

    printf("Strength: %d\n", strength);

    return 0;
}