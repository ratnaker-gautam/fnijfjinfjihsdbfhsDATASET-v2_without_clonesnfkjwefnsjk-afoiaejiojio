//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: interoperable
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8

// Function prototypes
int validate_password(const char *password);
int has_uppercase(const char *password);
int has_lowercase(const char *password);
int has_digit(const char *password);
int has_special_char(const char *password);
void print_strength(int strength);

int main() {
    char password[100];
    int strength;

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from fgets
    password[strcspn(password, "\n")] = 0;

    strength = validate_password(password);
    print_strength(strength);

    return 0;
}

int validate_password(const char *password) {
    int length = strlen(password);
    if (length < MIN_LENGTH) {
        return 0; // Weak
    }

    int score = 1; // Start with a base score

    if (has_uppercase(password)) score++;
    if (has_lowercase(password)) score++;
    if (has_digit(password)) score++;
    if (has_special_char(password)) score++;

    return score;
}

int has_uppercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_lowercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_digit(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            return 1;
        }
    }
    return 0;
}

int has_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\",.<>?/\\|`~";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

void print_strength(int strength) {
    switch (strength) {
        case 0:
            printf("Password is too weak! It must be at least %d characters long.\n", MIN_LENGTH);
            break;
        case 1:
            printf("Very Weak Password! Try adding uppercase letters, lowercase letters, digits, and special characters.\n");
            break;
        case 2:
            printf("Weak Password! Consider making it stronger by adding more complexity.\n");
            break;
        case 3:
            printf("Strong Password! Good job, but you can still improve it.\n");
            break;
        case 4:
            printf("Very Strong Password! Excellent choice!\n");
            break;
        default:
            printf("Unknown strength calculation. Please check the conditions.\n");
    }
}