//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: high level of detail
// Password Strength Checker in C
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Define the structure for the password
struct Password {
    char *password;
    int length;
    int uppercase;
    int lowercase;
    int digits;
    int special;
    int length_score;
    int char_score;
    int score;
};

// Function to check the length of the password
int check_length(struct Password *password) {
    if (password->length < 8) {
        password->length_score = 0;
    } else if (password->length >= 8 && password->length <= 12) {
        password->length_score = 1;
    } else if (password->length > 12) {
        password->length_score = 2;
    }
}

// Function to check the characters in the password
int check_characters(struct Password *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digits = 0;
    int has_special = 0;

    for (int i = 0; i < password->length; i++) {
        char c = password->password[i];
        if (c >= 'A' && c <= 'Z') {
            has_uppercase = 1;
        } else if (c >= 'a' && c <= 'z') {
            has_lowercase = 1;
        } else if (c >= '0' && c <= '9') {
            has_digits = 1;
        } else if (c == ' ' || c == '\t' || c == '\n') {
            has_special = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_digits && has_special) {
        password->char_score = 4;
    } else if (has_uppercase && has_lowercase && has_digits) {
        password->char_score = 3;
    } else if (has_uppercase && has_lowercase && has_special) {
        password->char_score = 2;
    } else if (has_uppercase && has_digits && has_special) {
        password->char_score = 2;
    } else if (has_lowercase && has_digits && has_special) {
        password->char_score = 2;
    } else if (has_uppercase && has_lowercase) {
        password->char_score = 1;
    } else if (has_uppercase && has_digits) {
        password->char_score = 1;
    } else if (has_lowercase && has_digits) {
        password->char_score = 1;
    } else if (has_uppercase && has_special) {
        password->char_score = 1;
    } else if (has_lowercase && has_special) {
        password->char_score = 1;
    } else {
        password->char_score = 0;
    }
}

// Function to calculate the score of the password
int calculate_score(struct Password *password) {
    password->score = password->length_score + password->char_score;
}

// Function to print the results of the password
void print_results(struct Password *password) {
    printf("Password: %s\n", password->password);
    printf("Length: %d\n", password->length);
    printf("Uppercase: %d\n", password->uppercase);
    printf("Lowercase: %d\n", password->lowercase);
    printf("Digits: %d\n", password->digits);
    printf("Special: %d\n", password->special);
    printf("Length Score: %d\n", password->length_score);
    printf("Character Score: %d\n", password->char_score);
    printf("Score: %d\n", password->score);
}

int main() {
    struct Password password;
    password.password = "password1234";
    password.length = strlen(password.password);
    check_length(&password);
    check_characters(&password);
    calculate_score(&password);
    print_results(&password);
    return 0;
}