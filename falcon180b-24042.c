//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASS_LENGTH 64
#define MIN_PASS_LENGTH 8
#define MIN_NUMERIC 1
#define MIN_SPECIAL 1
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1

void generate_password(char *password, int length) {
    const char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?";
    for (int i = 0; i < length; i++) {
        password[i] = chars[rand() % strlen(chars)];
    }
    password[length] = '\0';
}

int check_password_strength(char *password) {
    int length = strlen(password);
    if (length < MIN_PASS_LENGTH) {
        return 0;
    }
    int numeric_count = 0;
    int special_count = 0;
    int uppercase_count = 0;
    int lowercase_count = 0;
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isdigit(c)) {
            numeric_count++;
        } else if (strchr("!@#$%^&*()_+-=[]{}|;:,.<>?", c)) {
            special_count++;
        } else if (isupper(c)) {
            uppercase_count++;
        } else if (islower(c)) {
            lowercase_count++;
        }
    }
    if (numeric_count < MIN_NUMERIC) {
        return 0;
    }
    if (special_count < MIN_SPECIAL) {
        return 0;
    }
    if (uppercase_count < MIN_UPPERCASE) {
        return 0;
    }
    if (lowercase_count < MIN_LOWERCASE) {
        return 0;
    }
    return 1;
}

int main() {
    srand(time(NULL));
    int pass_length = rand() % (MAX_PASS_LENGTH - MIN_PASS_LENGTH + 1) + MIN_PASS_LENGTH;
    char password[MAX_PASS_LENGTH];
    generate_password(password, pass_length);
    printf("Your password is: %s\n", password);
    if (check_password_strength(password)) {
        printf("Password strength: Strong\n");
    } else {
        printf("Password strength: Weak\n");
    }
    return 0;
}