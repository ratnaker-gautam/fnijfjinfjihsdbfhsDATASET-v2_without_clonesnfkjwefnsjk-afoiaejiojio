//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: safe
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

// Function to check password strength
int check_password(const char* password) {
    // Check password length
    if (strlen(password) < 8) {
        return 0; // Weak password
    }
    
    // Check for uppercase letter
    if (!strchr(password, 'A') &&!strchr(password, 'B') &&!strchr(password, 'C') &&!strchr(password, 'D') &&!strchr(password, 'E') &&!strchr(password, 'F') &&!strchr(password, 'G') &&!strchr(password, 'H') &&!strchr(password, 'I') &&!strchr(password, 'J') &&!strchr(password, 'K') &&!strchr(password, 'L') &&!strchr(password, 'M') &&!strchr(password, 'N') &&!strchr(password, 'O') &&!strchr(password, 'P') &&!strchr(password, 'Q') &&!strchr(password, 'R') &&!strchr(password, 'S') &&!strchr(password, 'T') &&!strchr(password, 'U') &&!strchr(password, 'V') &&!strchr(password, 'W') &&!strchr(password, 'X') &&!strchr(password, 'Y') &&!strchr(password, 'Z')) {
        return 0; // Weak password
    }
    
    // Check for lowercase letter
    if (!strchr(password, 'a') &&!strchr(password, 'b') &&!strchr(password, 'c') &&!strchr(password, 'd') &&!strchr(password, 'e') &&!strchr(password, 'f') &&!strchr(password, 'g') &&!strchr(password, 'h') &&!strchr(password, 'i') &&!strchr(password, 'j') &&!strchr(password, 'k') &&!strchr(password, 'l') &&!strchr(password,'m') &&!strchr(password, 'n') &&!strchr(password, 'o') &&!strchr(password, 'p') &&!strchr(password, 'q') &&!strchr(password, 'r') &&!strchr(password,'s') &&!strchr(password, 't') &&!strchr(password, 'u') &&!strchr(password, 'v') &&!strchr(password, 'w') &&!strchr(password, 'x') &&!strchr(password, 'y') &&!strchr(password, 'z')) {
        return 0; // Weak password
    }
    
    // Check for number
    if (!strchr(password, '0') &&!strchr(password, '1') &&!strchr(password, '2') &&!strchr(password, '3') &&!strchr(password, '4') &&!strchr(password, '5') &&!strchr(password, '6') &&!strchr(password, '7') &&!strchr(password, '8') &&!strchr(password, '9')) {
        return 0; // Weak password
    }
    
    // Check for special character
    if (!strchr(password, '!')) {
        return 0; // Weak password
    }
    
    // Check for user's name or email address
    if (strstr(password, "name") || strstr(password, "email")) {
        return 0; // Weak password
    }
    
    // Password is strong
    return 1;
}

int main() {
    // Get user input
    char* password = "StrongPassword123!";
    
    // Check password strength
    int strength = check_password(password);
    
    // Output password strength
    if (strength == 1) {
        printf("Password is strong.\n");
    } else if (strength == 0) {
        printf("Password is weak.\n");
    } else {
        printf("Invalid password.\n");
    }
    
    return 0;
}