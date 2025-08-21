//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: invasive
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

int has_uppercase(const char *password) {
    while (*password) {
        if (isupper(*password)) return 1;
        password++;
    }
    return 0;
}

int has_lowercase(const char *password) {
    while (*password) {
        if (islower(*password)) return 1;
        password++;
    }
    return 0;
}

int has_digit(const char *password) {
    while (*password) {
        if (isdigit(*password)) return 1;
        password++;
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    while (*password) {
        if (strchr(special_chars, *password)) return 1;
        password++;
    }
    return 0;
}

int check_password_strength(const char *password) {
    int length = strlen(password);
    
    if (length < MIN_LENGTH) {
        printf("Password is too short. It should be at least %d characters.\n", MIN_LENGTH);
        return 0;
    }
    if (length > MAX_LENGTH) {
        printf("Password is too long. It should be no more than %d characters.\n", MAX_LENGTH);
        return 0;
    }
    if (!has_uppercase(password)) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }
    if (!has_lowercase(password)) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }
    if (!has_digit(password)) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }
    if (!has_special_char(password)) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    printf("Password is strong!\n");
    return 1;
}

void get_password(char *buffer, size_t size) {
    printf("Enter your password: ");
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove the trailing newline character
}

int main() {
    char password[1024]; // Increased buffer to accommodate longer input

    get_password(password, sizeof(password)); // Get the password from user
    check_password_strength(password); // Check the strength

    return 0;
}