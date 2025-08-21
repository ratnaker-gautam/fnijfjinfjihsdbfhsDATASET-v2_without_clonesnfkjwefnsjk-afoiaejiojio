//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: relaxed
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 128

// Function prototypes
int check_length(const char *password);
int check_uppercase(const char *password);
int check_lowercase(const char *password);
int check_digit(const char *password);
int check_special_char(const char *password);
void evaluate_strength(int score);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Welcome to the Password Strength Checker!\n");
    printf("Please enter your password (max %d characters):\n", MAX_PASSWORD_LENGTH - 1);
    
    if (fgets(password, MAX_PASSWORD_LENGTH, stdin) != NULL) {
        // Remove newline character if present
        password[strcspn(password, "\n")] = '\0';
        printf("You entered: %s\n", password);

        // Check password strength
        int score = 0;
        score += check_length(password);
        score += check_uppercase(password);
        score += check_lowercase(password);
        score += check_digit(password);
        score += check_special_char(password);

        // Evaluate the overall password strength
        evaluate_strength(score);
    } else {
        printf("Input error! Please try again.\n");
    }

    return 0;
}

int check_length(const char *password) {
    if (strlen(password) >= 8) {
        printf("Length: Good (%lu characters)\n", strlen(password));
        return 1;
    } else {
        printf("Length: Weak (less than 8 characters)\n");
        return 0;
    }
}

int check_uppercase(const char *password) {
    for (size_t i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            printf("Uppercase Character: Present\n");
            return 1;
        }
    }
    printf("Uppercase Character: Absent\n");
    return 0;
}

int check_lowercase(const char *password) {
    for (size_t i = 0; i < strlen(password); i++) {
        if (islower(password[i])) {
            printf("Lowercase Character: Present\n");
            return 1;
        }
    }
    printf("Lowercase Character: Absent\n");
    return 0;
}

int check_digit(const char *password) {
    for (size_t i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            printf("Digit: Present\n");
            return 1;
        }
    }
    printf("Digit: Absent\n");
    return 0;
}

int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()-_=+[]{};:'\",.<>?/\\|`~";
    
    for (size_t i = 0; i < strlen(password); i++) {
        if (strchr(special_chars, password[i])) {
            printf("Special Character: Present\n");
            return 1;
        }
    }
    printf("Special Character: Absent\n");
    return 0;
}

void evaluate_strength(int score) {
    printf("\nPassword Strength Evaluation:\n");
    if (score == 5) {
        printf("Your password is STRONG! 💪\n");
    } else if (score == 4) {
        printf("Your password is MODERATE. Consider adding more complexity!\n");
    } else if (score == 3) {
        printf("Your password is WEAK. Try to enhance it!\n");
    } else {
        printf("Your password is VERY WEAK. Please create a stronger password!\n");
    }
}