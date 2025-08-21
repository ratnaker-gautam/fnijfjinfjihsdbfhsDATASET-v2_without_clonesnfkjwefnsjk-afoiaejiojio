//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: imaginative
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20

// Function prototypes
int check_length(const char *password);
int check_lowercase(const char *password);
int check_uppercase(const char *password);
int check_digit(const char *password);
int check_special_char(const char *password);
int strength_meter(int score);
void print_strength(int score);

int main() {
    char password[MAX_LENGTH + 1];
    int strength_score = 0;

    printf("Welcome, Brave Adventurer! Enter your mystical password (8 to 20 characters): ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline character

    printf("Deciphering the magic... Your password strength is:\n");

    strength_score += check_length(password);
    strength_score += check_lowercase(password);
    strength_score += check_uppercase(password);
    strength_score += check_digit(password);
    strength_score += check_special_char(password);

    print_strength(strength_score);

    return 0;
}

int check_length(const char *password) {
    if (strlen(password) < MIN_LENGTH || strlen(password) > MAX_LENGTH) {
        printf("- The ancient code demands a password of length between %d and %d characters! (Score: 0)\n", MIN_LENGTH, MAX_LENGTH);
        return 0;
    }
    printf("- Length check: Passed (Score: 1)\n");
    return 1;
}

int check_lowercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            printf("- The whispers of the shadows have been heeded! (Score: 1)\n");
            return 1;
        }
    }
    printf("- The darkness lingers... Add some lowercase letters! (Score: 0)\n");
    return 0;
}

int check_uppercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            printf("- The flames of the phoenix rise with uppercase letters! (Score: 1)\n");
            return 1;
        }
    }
    printf("- The sky is grey without uppercase letters. (Score: 0)\n");
    return 0;
}

int check_digit(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            printf("- The guardians have approved your numerals! (Score: 1)\n");
            return 1;
        }
    }
    printf("- The realm seeks numbers! (Score: 0)\n");
    return 0;
}

int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i])) {
            printf("- The runes have been etched! Special characters found! (Score: 1)\n");
            return 1;
        }
    }
    printf("- The magic has lost its essence without special characters! (Score: 0)\n");
    return 0;
}

void print_strength(int score) {
    printf("\nYour password strength score: %d/5\n", score);
    switch (score) {
        case 5:
            printf("🌟🌟🌟🌟🌟 Incredible! Your password is as strong as the strongest dragon! 🌟🌟🌟🌟🌟\n");
            break;
        case 4:
            printf("🌟🌟🌟🌟 Good job! You have crafted a robust password worthy of the ancient ones! 🌟🌟🌟🌟\n");
            break;
        case 3:
            printf("🌟🌟🌟 Moderate strength, but consider enchanting it with more complexity! 🌟🌟🌟\n");
            break;
        case 2:
            printf("🌟🌟 Somewhat weak, your password needs further fortification! 🌟🌟\n");
            break;
        case 1:
        case 0:
            printf("🌟 Oh no! Your password is vulnerable—time to summon some strength! 🌟\n");
            break;
        default:
            printf("An unexpected error has occurred in your magical quest!\n");
            break;
    }
}