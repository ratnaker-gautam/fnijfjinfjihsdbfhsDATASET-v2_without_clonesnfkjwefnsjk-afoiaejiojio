//MISTRAL-7B DATASET v1.0 Category: Password Strength Checker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define MIN_PASSWORD_LENGTH 8
#define MAX_TRIES 3
#define ALPHABET_SIZE 26
#define NUM_DIGITS 10
#define MIN_DIGITS 3
#define MIN_UPPERCASE 2
#define MIN_LOWERCASE 2
#define MIN_SPECIAL_CHAR 2
#define SPECIAL_CHARS "!@#$%^&*()_+-=[]{};:\"<>,.?/| \\"
bool is_valid_password(const char *password) {
    size_t password_length = strlen(password);
    if (password_length < MIN_PASSWORD_LENGTH) {
        return false;
    }
    int digits_count = 0;
    int uppercase_count = 0;
    int lowercase_count = 0;
    int special_chars_count = 0;
    bool contains_special_chars = false;
    for (size_t i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            digits_count++;
        } else if (isupper(password[i])) {
            uppercase_count++;
        } else if (islower(password[i])) {
            lowercase_count++;
        } else if (strchr(SPECIAL_CHARS, password[i]) != NULL) {
            contains_special_chars = true;
            special_chars_count++;
        }
    }
    if (digits_count < MIN_DIGITS || uppercase_count < MIN_UPPERCASE || lowercase_count < MIN_LOWERCASE ||
        (contains_special_chars && special_chars_count < MIN_SPECIAL_CHAR)) {
        return false;
    }
    return true;
}
int main() {
    char password[MIN_PASSWORD_LENGTH + 1] = {0};
    int tries = 0;
    printf("Enter a strong password:\n");
    while (is_valid_password(password) == false && tries < MAX_TRIES) {
        fgets(password, sizeof(password), stdin);
        password[strcspn(password, "\n")] = '\0';
        tries++;
        if (tries < MAX_TRIES) {
            printf("Password is not strong enough. Try again:\n");
        }
    }
    if (tries == MAX_TRIES) {
        printf("Maximum number of tries exceeded.\n");
    } else {
        printf("Password is strong enough.\n");
    }
    return 0;
}