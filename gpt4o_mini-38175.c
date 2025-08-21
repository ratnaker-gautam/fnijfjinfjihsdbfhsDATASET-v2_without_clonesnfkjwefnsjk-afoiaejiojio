//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: genius
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

int has_lowercase(const char *password);
int has_uppercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
int is_secure(const char *password);
void print_strength(int score);

int main() {
    char password[MAX_PASSWORD_LENGTH];
    printf("Enter your password (Max %d characters): ", MAX_PASSWORD_LENGTH - 1);
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    
    // Remove newline character from fgets
    password[strcspn(password, "\n")] = '\0';
    
    int score = is_secure(password);
    print_strength(score);
    
    return 0;
}

int has_lowercase(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) return 1;
    }
    return 0;
}

int has_uppercase(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) return 1;
    }
    return 0;
}

int has_digit(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) return 1;
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:,.<>?/`~";
    for (int i = 0; password[i]; i++) {
        if (strchr(special_chars, password[i])) return 1;
    }
    return 0;
}

int is_secure(const char *password) {
    int score = 0;
    int length = strlen(password);
    
    if (length >= 8) score++; // Length at least 8
    if (has_lowercase(password)) score++; // Contains lowercase
    if (has_uppercase(password)) score++; // Contains uppercase
    if (has_digit(password)) score++; // Contains digit
    if (has_special_char(password)) score++; // Contains special character
    
    return score;
}

void print_strength(int score) {
    switch (score) {
        case 0:
        case 1:
            printf("Your password is Very Weak! Try adding more complexity.\n");
            break;
        case 2:
            printf("Your password is Weak. Consider using a mix of characters.\n");
            break;
        case 3:
            printf("Your password is Moderate. It's a good start, but you can do better.\n");
            break;
        case 4:
            printf("Your password is Strong! Great job keeping your account safe.\n");
            break;
        case 5:
            printf("Your password is Very Strong! You are a cybersecurity warrior!\n");
            break;
        default:
            printf("Error calculating password strength.\n");
    }
}