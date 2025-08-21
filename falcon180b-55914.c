//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PASSWORD_LENGTH 16

void generate_password(char *password);
int is_password_strong(char *password);

int main() {
    char password[PASSWORD_LENGTH + 1];
    int i;

    srand(time(NULL));

    for (i = 0; i < 5; i++) {
        generate_password(password);
        printf("Password %d: %s\n", i + 1, password);
    }

    return 0;
}

void generate_password(char *password) {
    int i;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_-+=[]{}|;:,.<>?";
    int charset_length = strlen(charset);

    for (i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = charset[rand() % charset_length];
    }

    password[PASSWORD_LENGTH] = '\0';
}

int is_password_strong(char *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_char = 0;

    int i;
    for (i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else if (password[i] == '!' || password[i] == '@' ||
                   password[i] == '#' || password[i] == '$' ||
                   password[i] == '%' || password[i] == '^' ||
                   password[i] == '&' || password[i] == '*' ||
                   password[i] == '(' || password[i] == ')' ||
                   password[i] == '-' || password[i] == '+' ||
                   password[i] == '=' || password[i] == '{' ||
                   password[i] == '}' || password[i] == '[' ||
                   password[i] == ']' || password[i] == '|' ||
                   password[i] == ';' || password[i] == ':' ||
                   password[i] == ',' || password[i] == '.' ||
                   password[i] == '<' || password[i] == '>' ||
                   password[i] == '?' || password[i] == '/' ||
                   password[i] == '\\') {
            has_special_char = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special_char) {
        return 1;
    }

    return 0;
}