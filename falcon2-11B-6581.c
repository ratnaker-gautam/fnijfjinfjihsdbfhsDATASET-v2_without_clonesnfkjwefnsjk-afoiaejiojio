//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: innovative
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#define MAX_PASSWORD_LENGTH 20
#define MIN_PASSWORD_LENGTH 6
#define MIN_UPPERCASE_CHARACTERS 1
#define MIN_LOWERCASE_CHARACTERS 1
#define MIN_NUMERIC_CHARACTERS 1
#define MIN_SPECIAL_CHARACTERS 1

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int uppercase_count;
    int lowercase_count;
    int numeric_count;
    int special_count;
} Password;

bool check_password_strength(const char* password) {
    // Check password length
    if (strlen(password) < MIN_PASSWORD_LENGTH) {
        return false;
    }
    
    // Check for at least one uppercase character
    if (strspn(password, "ABCDEFGHIJKLMNOPQRSTUVWXYZ") == 0) {
        return false;
    }
    
    // Check for at least one lowercase character
    if (strspn(password, "abcdefghijklmnopqrstuvwxyz") == 0) {
        return false;
    }
    
    // Check for at least one numeric character
    if (strspn(password, "0123456789") == 0) {
        return false;
    }
    
    // Check for at least one special character
    if (strspn(password, "!@#$%^&*()_+-=[]{}|;:'\",.<>/?~`") == 0) {
        return false;
    }
    
    return true;
}

int main() {
    Password password;
    char password_input[MAX_PASSWORD_LENGTH];
    
    printf("Enter your password: ");
    fgets(password_input, sizeof(password_input), stdin);
    
    // Trim newline character from input
    password_input[strcspn(password_input, "\n")] = '\0';
    
    // Convert password to uppercase
    for (int i = 0; i < strlen(password_input); i++) {
        password_input[i] = toupper(password_input[i]);
    }
    
    // Check password strength
    if (check_password_strength(password_input)) {
        printf("Password strength: %s\n", "Strong");
    } else {
        printf("Password strength: %s\n", "Weak");
    }
    
    return 0;
}