//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: calm
#include <stdio.h>
#include <string.h>

// Function to check the strength of a password
int isPasswordStrong(char* password) {
    // Check if the password has at least 8 characters
    if (strlen(password) < 8) {
        printf("Password must have at least 8 characters.\n");
        return 0;
    }

    // Check if the password contains at least one uppercase letter
    if (strchr(password, 'A') == NULL || strchr(password, 'B') == NULL || strchr(password, 'C') == NULL ||
        strchr(password, 'D') == NULL || strchr(password, 'E') == NULL || strchr(password, 'F') == NULL ||
        strchr(password, 'G') == NULL || strchr(password, 'H') == NULL || strchr(password, 'I') == NULL ||
        strchr(password, 'J') == NULL || strchr(password, 'K') == NULL || strchr(password, 'L') == NULL ||
        strchr(password, 'M') == NULL || strchr(password, 'N') == NULL || strchr(password, 'O') == NULL ||
        strchr(password, 'P') == NULL || strchr(password, 'Q') == NULL || strchr(password, 'R') == NULL ||
        strchr(password, 'S') == NULL || strchr(password, 'T') == NULL || strchr(password, 'U') == NULL ||
        strchr(password, 'V') == NULL || strchr(password, 'W') == NULL || strchr(password, 'X') == NULL ||
        strchr(password, 'Y') == NULL || strchr(password, 'Z') == NULL) {
        printf("Password must contain at least one uppercase letter.\n");
        return 0;
    }

    // Check if the password contains at least one lowercase letter
    if (strchr(password, 'a') == NULL || strchr(password, 'b') == NULL || strchr(password, 'c') == NULL ||
        strchr(password, 'd') == NULL || strchr(password, 'e') == NULL || strchr(password, 'f') == NULL ||
        strchr(password, 'g') == NULL || strchr(password, 'h') == NULL || strchr(password, 'i') == NULL ||
        strchr(password, 'j') == NULL || strchr(password, 'k') == NULL || strchr(password, 'l') == NULL ||
        strchr(password,'m') == NULL || strchr(password, 'n') == NULL || strchr(password, 'o') == NULL ||
        strchr(password, 'p') == NULL || strchr(password, 'q') == NULL || strchr(password, 'r') == NULL ||
        strchr(password,'s') == NULL || strchr(password, 't') == NULL || strchr(password, 'u') == NULL ||
        strchr(password, 'v') == NULL || strchr(password, 'w') == NULL || strchr(password, 'x') == NULL ||
        strchr(password, 'y') == NULL || strchr(password, 'z') == NULL) {
        printf("Password must contain at least one lowercase letter.\n");
        return 0;
    }

    // Check if the password contains at least one digit
    if (strchr(password, '0') == NULL || strchr(password, '1') == NULL || strchr(password, '2') == NULL ||
        strchr(password, '3') == NULL || strchr(password, '4') == NULL || strchr(password, '5') == NULL ||
        strchr(password, '6') == NULL || strchr(password, '7') == NULL || strchr(password, '8') == NULL ||
        strchr(password, '9') == NULL) {
        printf("Password must contain at least one digit.\n");
        return 0;
    }

    // Check if the password contains at least one special character
    if (strchr(password, '!') == NULL || strchr(password, '@') == NULL || strchr(password, '#') == NULL ||
        strchr(password, '$') == NULL || strchr(password, '%') == NULL || strchr(password, '^') == NULL ||
        strchr(password, '&') == NULL || strchr(password, '*') == NULL || strchr(password, '(') == NULL ||
        strchr(password, ')') == NULL || strchr(password, '-') == NULL || strchr(password, '_') == NULL ||
        strchr(password, '+') == NULL || strchr(password, '=') == NULL || strchr(password, '[') == NULL ||
        strchr(password, ']') == NULL || strchr(password, '\\') == NULL || strchr(password, ';') == NULL ||
        strchr(password, ':') == NULL || strchr(password, '\'') == NULL || strchr(password, ',') == NULL ||
        strchr(password, '.') == NULL || strchr(password, '/') == NULL || strchr(password, '{') == NULL ||
        strchr(password, '}') == NULL || strchr(password, '|') == NULL || strchr(password, '~') == NULL) {
        printf("Password must contain at least one special character.\n");
        return 0;
    }

    // Check if the password contains at least one symbol
    if (strchr(password, '$') == NULL || strchr(password, '%') == NULL || strchr(password, '^') == NULL ||
        strchr(password, '&') == NULL || strchr(password, '*') == NULL || strchr(password, '+') == NULL ||
        strchr(password, '=') == NULL || strchr(password, '>') == NULL || strchr(password, '<') == NULL ||
        strchr(password, '\\') == NULL || strchr(password, ';') == NULL || strchr(password, ':') == NULL ||
        strchr(password, '\'') == NULL || strchr(password, ',') == NULL || strchr(password, '.') == NULL ||
        strchr(password, '/') == NULL || strchr(password, '{') == NULL || strchr(password, '}') == NULL ||
        strchr(password, '|') == NULL || strchr(password, '~') == NULL) {
        printf("Password must contain at least one symbol.\n");
        return 0;
    }

    // If all checks pass, the password is strong
    printf("Password is strong.\n");
    return 1;
}

int main() {
    char* password = "P@ssw0rd";
    if (isPasswordStrong(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }
    return 0;
}