//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PASSWORD_LENGTH 10
#define UPPERCASE 26
#define LOWERCASE 26
#define NUMERIC 10
#define SPECIAL 10

int check_password_strength(char *password) {
    int strength = 0;

    if (strlen(password) < PASSWORD_LENGTH) {
        return 0;
    }

    if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') || strchr(password, '$') || strchr(password, '%') || strchr(password, '^') || strchr(password, '&') || strchr(password, '*') || strchr(password, '(') || strchr(password, ')') || strchr(password, '-') || strchr(password, '+') || strchr(password, '=') || strchr(password, '[') || strchr(password, ']') || strchr(password, '{') || strchr(password, '}') || strchr(password, ':') || strchr(password, ';') || strchr(password, '\'') || strchr(password, '"') || strchr(password, ',')) {
        strength++;
    }

    if (strchr(password, 'A') || strchr(password, 'B') || strchr(password, 'C') || strchr(password, 'D') || strchr(password, 'E') || strchr(password, 'F') || strchr(password, 'G') || strchr(password, 'H') || strchr(password, 'I') || strchr(password, 'J') || strchr(password, 'K') || strchr(password, 'L') || strchr(password, 'M') || strchr(password, 'N') || strchr(password, 'O') || strchr(password, 'P') || strchr(password, 'Q') || strchr(password, 'R') || strchr(password, 'S') || strchr(password, 'T') || strchr(password, 'U') || strchr(password, 'V') || strchr(password, 'W') || strchr(password, 'X') || strchr(password, 'Y') || strchr(password, 'Z')) {
        strength++;
    }

    if (strchr(password, 'a') || strchr(password, 'b') || strchr(password, 'c') || strchr(password, 'd') || strchr(password, 'e') || strchr(password, 'f') || strchr(password, 'g') || strchr(password, 'h') || strchr(password, 'i') || strchr(password, 'j') || strchr(password, 'k') || strchr(password, 'l') || strchr(password, 'm') || strchr(password, 'n') || strchr(password, 'o') || strchr(password, 'p') || strchr(password, 'q') || strchr(password, 'r') || strchr(password, 's') || strchr(password, 't') || strchr(password, 'u') || strchr(password, 'v') || strchr(password, 'w') || strchr(password, 'x') || strchr(password, 'y') || strchr(password, 'z')) {
        strength++;
    }

    if (strchr(password, '1') || strchr(password, '2') || strchr(password, '3') || strchr(password, '4') || strchr(password, '5') || strchr(password, '6') || strchr(password, '7') || strchr(password, '8') || strchr(password, '9') || strchr(password, '0')) {
        strength++;
    }

    if (strchr(password, '!') || strchr(password, '@') || strchr(password, '#') || strchr(password, '$') || strchr(password, '%') || strchr(password, '^') || strchr(password, '&') || strchr(password, '*') || strchr(password, '(') || strchr(password, ')') || strchr(password, '-') || strchr(password, '+') || strchr(password, '=') || strchr(password, '[') || strchr(password, ']') || strchr(password, '{') || strchr(password, '}') || strchr(password, ':') || strchr(password, ';') || strchr(password, '\'') || strchr(password, '"') || strchr(password, ',')) {
        strength++;
    }

    return strength;
}

int main() {
    char password[100];
    int strength;

    printf("Enter your password: ");
    fgets(password, 100, stdin);

    strength = check_password_strength(password);

    if (strength == 0) {
        printf("Your password is too weak!\n");
    } else if (strength == 1) {
        printf("Your password is moderately strong!\n");
    } else if (strength == 2) {
        printf("Your password is very strong!\n");
    } else if (strength == 3) {
        printf("Your password is extremely strong!\n");
    }

    return 0;
}