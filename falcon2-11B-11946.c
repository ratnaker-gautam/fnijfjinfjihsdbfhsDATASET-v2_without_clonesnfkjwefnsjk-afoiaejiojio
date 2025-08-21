//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <string.h>

// Function to check password strength
int is_strong_password(char *password) {
    // Minimum length of password
    int min_length = 8;

    // Minimum number of uppercase characters
    int min_upper_case = 1;

    // Minimum number of lowercase characters
    int min_lower_case = 1;

    // Minimum number of digits
    int min_digits = 1;

    // Minimum number of special characters
    int min_special_characters = 1;

    // Check if password length is at least the minimum length
    if (strlen(password) < min_length) {
        return 0;
    }

    // Check if password contains at least one uppercase character
    if (strchr(password, 'A') == NULL || strchr(password, 'B') == NULL || strchr(password, 'C') == NULL || strchr(password, 'D') == NULL || strchr(password, 'E') == NULL || strchr(password, 'F') == NULL || strchr(password, 'G') == NULL || strchr(password, 'H') == NULL || strchr(password, 'I') == NULL || strchr(password, 'J') == NULL || strchr(password, 'K') == NULL || strchr(password, 'L') == NULL || strchr(password, 'M') == NULL || strchr(password, 'N') == NULL || strchr(password, 'O') == NULL || strchr(password, 'P') == NULL || strchr(password, 'Q') == NULL || strchr(password, 'R') == NULL || strchr(password, 'S') == NULL || strchr(password, 'T') == NULL || strchr(password, 'U') == NULL || strchr(password, 'V') == NULL || strchr(password, 'W') == NULL || strchr(password, 'X') == NULL || strchr(password, 'Y') == NULL || strchr(password, 'Z') == NULL) {
        return 0;
    }

    // Check if password contains at least one lowercase character
    if (strchr(password, 'a') == NULL || strchr(password, 'b') == NULL || strchr(password, 'c') == NULL || strchr(password, 'd') == NULL || strchr(password, 'e') == NULL || strchr(password, 'f') == NULL || strchr(password, 'g') == NULL || strchr(password, 'h') == NULL || strchr(password, 'i') == NULL || strchr(password, 'j') == NULL || strchr(password, 'k') == NULL || strchr(password, 'l') == NULL || strchr(password,'m') == NULL || strchr(password, 'n') == NULL || strchr(password, 'o') == NULL || strchr(password, 'p') == NULL || strchr(password, 'q') == NULL || strchr(password, 'r') == NULL || strchr(password,'s') == NULL || strchr(password, 't') == NULL || strchr(password, 'u') == NULL || strchr(password, 'v') == NULL || strchr(password, 'w') == NULL || strchr(password, 'x') == NULL || strchr(password, 'y') == NULL || strchr(password, 'z') == NULL) {
        return 0;
    }

    // Check if password contains at least one digit
    if (strchr(password, '0') == NULL || strchr(password, '1') == NULL || strchr(password, '2') == NULL || strchr(password, '3') == NULL || strchr(password, '4') == NULL || strchr(password, '5') == NULL || strchr(password, '6') == NULL || strchr(password, '7') == NULL || strchr(password, '8') == NULL || strchr(password, '9') == NULL) {
        return 0;
    }

    // Check if password contains at least one special character
    if (strchr(password, '!') == NULL || strchr(password, '@') == NULL || strchr(password, '#') == NULL || strchr(password, '$') == NULL || strchr(password, '%') == NULL || strchr(password, '^') == NULL || strchr(password, '&') == NULL || strchr(password, '*') == NULL || strchr(password, '(') == NULL || strchr(password, ')') == NULL || strchr(password, '-') == NULL || strchr(password, '_') == NULL || strchr(password, '+') == NULL || strchr(password, '=') == NULL || strchr(password, '[') == NULL || strchr(password, ']') == NULL || strchr(password, '{') == NULL || strchr(password, '}') == NULL || strchr(password, '|') == NULL || strchr(password, ';') == NULL || strchr(password, ':') == NULL || strchr(password, '"') == NULL || strchr(password, '<') == NULL || strchr(password, '>') == NULL || strchr(password, ',') == NULL || strchr(password, '.') == NULL || strchr(password, '/') == NULL || strchr(password, '?') == NULL || strchr(password, '_') == NULL || strchr(password, '+') == NULL || strchr(password, '*') == NULL || strchr(password, '\\') == NULL || strchr(password, '~') == NULL) {
        return 0;
    }

    // Return 1 if password is strong, 0 otherwise
    return 1;
}

int main() {
    // Read password from user
    char password[100];
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);

    // Remove newline character from input
    password[strcspn(password, "\n")] = '\0';

    // Check password strength
    if (is_strong_password(password)) {
        printf("Password is strong.\n");
    } else {
        printf("Password is weak.\n");
    }

    return 0;
}