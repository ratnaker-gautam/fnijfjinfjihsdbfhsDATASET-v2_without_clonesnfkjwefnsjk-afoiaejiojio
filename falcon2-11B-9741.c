//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
#include <stdio.h>
#include <string.h>

// Function to check password strength
int checkPasswordStrength(char *password) {
    // Check if password is at least 8 characters long
    if (strlen(password) < 8) {
        return 0;
    }
    
    // Check if password contains at least one uppercase letter
    if (!strchr(password, 'A') ||!strchr(password, 'B') ||!strchr(password, 'C') ||!strchr(password, 'D') ||!strchr(password, 'E') ||!strchr(password, 'F') ||!strchr(password, 'G') ||!strchr(password, 'H') ||!strchr(password, 'I') ||!strchr(password, 'J') ||!strchr(password, 'K') ||!strchr(password, 'L') ||!strchr(password, 'M') ||!strchr(password, 'N') ||!strchr(password, 'O') ||!strchr(password, 'P') ||!strchr(password, 'Q') ||!strchr(password, 'R') ||!strchr(password, 'S') ||!strchr(password, 'T') ||!strchr(password, 'U') ||!strchr(password, 'V') ||!strchr(password, 'W') ||!strchr(password, 'X') ||!strchr(password, 'Y') ||!strchr(password, 'Z')) {
        return 0;
    }
    
    // Check if password contains at least one lowercase letter
    if (!strchr(password, 'a') ||!strchr(password, 'b') ||!strchr(password, 'c') ||!strchr(password, 'd') ||!strchr(password, 'e') ||!strchr(password, 'f') ||!strchr(password, 'g') ||!strchr(password, 'h') ||!strchr(password, 'i') ||!strchr(password, 'j') ||!strchr(password, 'k') ||!strchr(password, 'l') ||!strchr(password,'m') ||!strchr(password, 'n') ||!strchr(password, 'o') ||!strchr(password, 'p') ||!strchr(password, 'q') ||!strchr(password, 'r') ||!strchr(password,'s') ||!strchr(password, 't') ||!strchr(password, 'u') ||!strchr(password, 'v') ||!strchr(password, 'w') ||!strchr(password, 'x') ||!strchr(password, 'y') ||!strchr(password, 'z')) {
        return 0;
    }
    
    // Check if password contains at least one digit
    if (!strchr(password, '0') ||!strchr(password, '1') ||!strchr(password, '2') ||!strchr(password, '3') ||!strchr(password, '4') ||!strchr(password, '5') ||!strchr(password, '6') ||!strchr(password, '7') ||!strchr(password, '8') ||!strchr(password, '9')) {
        return 0;
    }
    
    // Check if password contains at least one special character
    if (!strchr(password, '!') ||!strchr(password, '@') ||!strchr(password, '#') ||!strchr(password, '$') ||!strchr(password, '%') ||!strchr(password, '^') ||!strchr(password, '&') ||!strchr(password, '*') ||!strchr(password, '(') ||!strchr(password, ')') ||!strchr(password, '-') ||!strchr(password, '_') ||!strchr(password, '+') ||!strchr(password, '=') ||!strchr(password, ';') ||!strchr(password, ':') ||!strchr(password, '"') ||!strchr(password, '\'') ||!strchr(password, '|')) {
        return 0;
    }
    
    // Check if password contains at least one of each character type
    if (!strchr(password, 'A') ||!strchr(password, 'a') ||!strchr(password, 'B') ||!strchr(password, 'b') ||!strchr(password, 'C') ||!strchr(password, 'c') ||!strchr(password, 'D') ||!strchr(password, 'd') ||!strchr(password, 'E') ||!strchr(password, 'e') ||!strchr(password, 'F') ||!strchr(password, 'f') ||!strchr(password, 'G') ||!strchr(password, 'g') ||!strchr(password, 'H') ||!strchr(password, 'h') ||!strchr(password, 'I') ||!strchr(password, 'i') ||!strchr(password, 'J') ||!strchr(password, 'j') ||!strchr(password, 'K') ||!strchr(password, 'k') ||!strchr(password, 'L') ||!strchr(password, 'l') ||!strchr(password, 'M') ||!strchr(password,'m') ||!strchr(password, 'N') ||!strchr(password, 'n') ||!strchr(password, 'O') ||!strchr(password, 'o') ||!strchr(password, 'P') ||!strchr(password, 'p') ||!strchr(password, 'Q') ||!strchr(password, 'q') ||!strchr(password, 'R') ||!strchr(password, 'r') ||!strchr(password, 'S') ||!strchr(password,'s') ||!strchr(password, 'T') ||!strchr(password, 't') ||!strchr(password, 'U') ||!strchr(password, 'u') ||!strchr(password, 'V') ||!strchr(password, 'v') ||!strchr(password, 'W') ||!strchr(password, 'w') ||!strchr(password, 'X') ||!strchr(password, 'x') ||!strchr(password, 'Y') ||!strchr(password, 'y') ||!strchr(password, 'Z') ||!strchr(password, 'z')) {
        return 0;
    }
    
    // Check if password contains at least one digit and one special character
    if (!strchr(password, '0') ||!strchr(password, '1') ||!strchr(password, '2') ||!strchr(password, '3') ||!strchr(password, '4') ||!strchr(password, '5') ||!strchr(password, '6') ||!strchr(password, '7') ||!strchr(password, '8') ||!strchr(password, '9') ||!strchr(password, '!') ||!strchr(password, '@') ||!strchr(password, '#') ||!strchr(password, '$') ||!strchr(password, '%') ||!strchr(password, '^') ||!strchr(password, '&') ||!strchr(password, '*') ||!strchr(password, '(') ||!strchr(password, ')') ||!strchr(password, '-') ||!strchr(password, '_') ||!strchr(password, '+') ||!strchr(password, '=') ||!strchr(password, ';') ||!strchr(password, ':') ||!strchr(password, '"') ||!strchr(password, '\'') ||!strchr(password, '|')) {
        return 0;
    }
    
    // Return 1 if password is strong, 0 otherwise
    return 1;
}

int main() {
    char password[100];
    printf("Enter your password: ");
    scanf("%s", password);
    
    int strength = checkPasswordStrength(password);
    
    if (strength == 1) {
        printf("Password is strong!\n");
    } else {
        printf("Password is weak!\n");
    }
    
    return 0;
}