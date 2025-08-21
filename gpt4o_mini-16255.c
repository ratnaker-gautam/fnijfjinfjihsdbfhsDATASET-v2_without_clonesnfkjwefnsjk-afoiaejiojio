//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Function declarations
int check_length(const char *password);
int check_uppercase(const char *password);
int check_lowercase(const char *password);
int check_digit(const char *password);
int check_special_char(const char *password);
void suggest_improvements(const char *password);

int main() {
    char password[MAX_PASSWORD_LENGTH];

    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character if present
    password[strcspn(password, "\n")] = 0;

    printf("\nPassword Strength Assessment:\n");
    int strength = 0;

    if (check_length(password)) {
        strength++;
    }
    
    if (check_uppercase(password)) {
        strength++;
    }
    
    if (check_lowercase(password)) {
        strength++;
    }
    
    if (check_digit(password)) {
        strength++;
    }
    
    if (check_special_char(password)) {
        strength++;
    }

    printf("Strength Level: %d/5\n", strength);

    if (strength < 3) {
        printf("Your password is weak. Suggestions for improvement:\n");
        suggest_improvements(password);
    } else {
        printf("Your password is strong. Well done!\n");
    }

    return 0;
}

int check_length(const char *password) {
    if (strlen(password) >= 8) {
        printf("- Length: Good (8 or more characters)\n");
        return 1;
    }
    printf("- Length: Poor (less than 8 characters)\n");
    return 0;
}

int check_uppercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            printf("- Uppercase Letters: Good\n");
            return 1;
        }
    }
    printf("- Uppercase Letters: Poor (no uppercase letters)\n");
    return 0;
}

int check_lowercase(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            printf("- Lowercase Letters: Good\n");
            return 1;
        }
    }
    printf("- Lowercase Letters: Poor (no lowercase letters)\n");
    return 0;
}

int check_digit(const char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            printf("- Digits: Good\n");
            return 1;
        }
    }
    printf("- Digits: Poor (no digits)\n");
    return 0;
}

int check_special_char(const char *password) {
    const char *special_chars = "!@#$%^&*()_-+=<>,.?/;:'\"[]{}|`~";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i])) {
            printf("- Special Characters: Good\n");
            return 1;
        }
    }
    printf("- Special Characters: Poor (no special characters)\n");
    return 0;
}

void suggest_improvements(const char *password) {
    if (strlen(password) < 8) {
        printf("Consider making your password at least 8 characters long.\n");
    }
    if (!check_uppercase(password)) {
        printf("Include at least one uppercase letter.\n");
    }
    if (!check_lowercase(password)) {
        printf("Include at least one lowercase letter.\n");
    }
    if (!check_digit(password)) {
        printf("Include at least one number.\n");
    }
    if (!check_special_char(password)) {
        printf("Include at least one special character.\n");
    }
}