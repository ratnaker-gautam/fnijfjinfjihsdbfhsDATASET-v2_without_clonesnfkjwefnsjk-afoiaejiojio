//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

void print_color(const char *color, const char *message) {
    printf("%s%s\033[0m", color, message);
}

int evaluate_password_strength(const char *password) {
    int length_score = 0;
    int upper_score = 0;
    int lower_score = 0;
    int digit_score = 0;
    int special_score = 0;

    if (strlen(password) >= 8) length_score = 1;

    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) upper_score = 1;
        if (islower(password[i])) lower_score = 1;
        if (isdigit(password[i])) digit_score = 1;
        if (ispunct(password[i])) special_score = 1;
    }

    return length_score + upper_score + lower_score + digit_score + special_score;
}

void password_strength_feedback(const char *password) {
    int strength = evaluate_password_strength(password);

    if (strength == 5) {
        print_color("\033[1;32m", "Your password is Very Strong!\n");
    } else if (strength == 4) {
        print_color("\033[1;36m", "Your password is Strong!\n");
    } else if (strength == 3) {
        print_color("\033[1;33m", "Your password is Moderate.\n");
    } else if (strength == 2) {
        print_color("\033[1;35m", "Your password is Weak.\n");
    } else {
        print_color("\033[1;31m", "Your password is Very Weak!\n");
    }
}

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Artistic Password Strength Checker!\n");
    printf("Please enter your password: ");
    
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove the newline character from the password
    password[strcspn(password, "\n")] = '\0';

    if (strlen(password) == 0) {
        print_color("\033[1;31m", "You entered an empty password!\n");
    } else {
        password_strength_feedback(password);
    }

    printf("\nThanks for using the Password Strength Checker!\n");
    printf("Stay safe and secure!\n");

    return 0;
}