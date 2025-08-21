//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100
#define DEFAULT_BOTS 5

void display_intro();
int check_password_strength(char *password);
void display_strength(int strength_score);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    display_intro();

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);

    // Remove the newline character from the string if present
    size_t len = strlen(password);
    if (len > 0 && password[len - 1] == '\n') {
        password[len - 1] = '\0';
    }

    int strength_score = check_password_strength(password);
    display_strength(strength_score);

    return 0;
}

void display_intro() {
    printf("********************************\n");
    printf("*  Welcome to the Password     *\n");
    printf("*  Strength Checker            *\n");
    printf("*  Cyberpunk Edition           *\n");
    printf("********************************\n\n");
    printf("In the neon-lit world of 2099, weak passwords are a gateway to the underworld.\n");
    printf("Ensure your credentials are strong enough to keep the hacker bots at bay.\n");
    printf("========================================\n\n");
}

int check_password_strength(char *password) {
    int length_score = 0, special_char_score = 0, upper_case_score = 0, lower_case_score = 0, digit_score = 0;
    int length = strlen(password);

    // Length criteria
    if (length >= 8 && length <= 20) {
        length_score = 1;
    } else if (length > 20) {
        length_score = 2;
    }
    
    // Content criteria
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_case_score = 1;
        } else if (islower(password[i])) {
            lower_case_score = 1;
        } else if (isdigit(password[i])) {
            digit_score = 1;
        } else if (strchr("!@#$%^&*()-_=+<>?", password[i])) {
            special_char_score = 1;
        }
    }

    return length_score + special_char_score + upper_case_score + lower_case_score + digit_score;
}

void display_strength(int strength_score) {
    printf("Strength Score: %d/5\n", strength_score);
    
    if (strength_score == 0) {
        printf("⚠️ Your password is weak! Hackers can break in very easily...\n");
    } else if (strength_score == 1) {
        printf("🔒 Weak Password! You have awakened the Cyberpunks!\n");
    } else if (strength_score == 2) {
        printf("🛡️ Fairly Strong Password. But we recommend enhancing your defenses.\n");
    } else if (strength_score == 3) {
        printf("💪 Strong Password! You've built a decent wall against the bot army.\n");
    } else if (strength_score == 4) {
        printf("🚀 Very Strong Password! The Cyberpunks are trembling at your defenses.\n");
    } else if (strength_score == 5) {
        printf("🦾 Ultra-Strong Password! The corporation's firewalls are in awe. You are a true hacker!\n");
    }
    printf("========================================\n");
}