//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 32

int is_valid_password(char* password);
int get_password_strength(char* password);

int main() {
    char password[MAX_LENGTH];
    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);
    int password_strength = get_password_strength(password);
    if (password_strength == 0) {
        printf("Password is too weak.\n");
    } else {
        printf("Password strength: %d\n", password_strength);
    }
    return 0;
}

int is_valid_password(char* password) {
    int length = strlen(password);
    if (length < MIN_LENGTH || length > MAX_LENGTH) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            return 0;
        }
    }
    return 1;
}

int get_password_strength(char* password) {
    int length = strlen(password);
    int lowercase = 0;
    int uppercase = 0;
    int numbers = 0;
    int symbols = 0;
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lowercase = 1;
        } else if (isupper(password[i])) {
            uppercase = 1;
        } else if (isdigit(password[i])) {
            numbers = 1;
        } else if (!isalnum(password[i])) {
            symbols = 1;
        }
    }
    int strength = 0;
    if (length >= 8) {
        strength++;
    }
    if (lowercase && uppercase) {
        strength++;
    } else if (lowercase || uppercase) {
        strength++;
    }
    if (numbers && symbols) {
        strength++;
    } else if (numbers || symbols) {
        strength++;
    }
    return strength;
}