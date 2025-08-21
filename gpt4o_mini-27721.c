//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 128
#define RED "\033[31m"
#define GREEN "\033[32m"
#define YELLOW "\033[33m"
#define RESET "\033[0m"

void display_welcome_message() {
    printf("========================================\n");
    printf("       NEON CYBER PASSWORD CHECKER      \n");
    printf("========================================\n");
    printf("In this dystopian digital age, protect your soul\n");
    printf("from the shadows lurking in the darkness.\n");
    printf("========================================\n");
}

int check_length(const char *password) {
    return strlen(password) >= 8; // Minimum length of 8
}

int check_uppercase(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) return 1;
    }
    return 0;
}

int check_lowercase(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (islower(password[i])) return 1;
    }
    return 0;
}

int check_numbers(const char *password) {
    for (int i = 0; password[i]; i++) {
        if (isdigit(password[i])) return 1;
    }
    return 0;
}

int check_special_characters(const char *password) {
    const char special_chars[] = "!@#$%^&*()-_=+[]{}|;:'\",.<>?/`~";
    for (int i = 0; password[i]; i++) {
        if (strchr(special_chars, password[i])) return 1;
    }
    return 0;
}

int calculate_strength(const char *password) {
    int strength = 0;
    strength += check_length(password);
    strength += check_uppercase(password);
    strength += check_lowercase(password);
    strength += check_numbers(password);
    strength += check_special_characters(password);

    return strength;
}

void display_strength(int strength) {
    if (strength < 3) {
        printf(RED "Your password is weak. Enhance it!\n" RESET);
    } else if (strength == 3) {
        printf(YELLOW "Your password is average. Try to make it stronger.\n" RESET);
    } else {
        printf(GREEN "Your password is strong! Protect your digital self!\n" RESET);
    }
}

void suggest_improvements(int strength) {
    if (strength < 3) {
        printf("Suggestions to improve password strength:\n");
        printf("- Use at least one uppercase letter.\n");
        printf("- Include at least one lowercase letter.\n");
        printf("- Add at least one number.\n");
        printf("- Incorporate special characters.\n");
    } else if (strength == 3) {
        printf("You can further enhance your password by:\n");
        printf("- Adding more characters (minimum 12 is recommended).\n");
        printf("- Mixing uppercase, lowercase, numbers, and special characters.\n");
    }
}

int main() {
    display_welcome_message();
    
    char password[MAX_LENGTH];
    
    printf("Enter your password (max %d characters): ", MAX_LENGTH - 1);
    fgets(password, MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Remove newline from input
    
    int strength = calculate_strength(password);
    display_strength(strength);
    suggest_improvements(strength);
    
    printf("\nRemember, in the cyber world, your password is your shield.\n");
    printf("========================================\n");
    
    return 0;
}