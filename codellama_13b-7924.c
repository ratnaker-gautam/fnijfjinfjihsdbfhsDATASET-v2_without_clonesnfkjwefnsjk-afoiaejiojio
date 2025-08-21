//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

#define PASSWORD_LENGTH 12
#define MIN_DIGITS 2
#define MIN_UPPERCASE 2
#define MIN_LOWERCASE 2
#define MIN_SPECIAL_CHARS 2

int main() {
    char password[PASSWORD_LENGTH + 1];
    int digits = 0;
    int uppercase = 0;
    int lowercase = 0;
    int special_chars = 0;
    int i;

    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);

    for (i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) {
            digits++;
        } else if (isupper(password[i])) {
            uppercase++;
        } else if (islower(password[i])) {
            lowercase++;
        } else {
            special_chars++;
        }
    }

    if (digits < MIN_DIGITS) {
        printf("Error: Password must contain at least %d digits\n", MIN_DIGITS);
    }

    if (uppercase < MIN_UPPERCASE) {
        printf("Error: Password must contain at least %d uppercase letters\n", MIN_UPPERCASE);
    }

    if (lowercase < MIN_LOWERCASE) {
        printf("Error: Password must contain at least %d lowercase letters\n", MIN_LOWERCASE);
    }

    if (special_chars < MIN_SPECIAL_CHARS) {
        printf("Error: Password must contain at least %d special characters\n", MIN_SPECIAL_CHARS);
    }

    if (digits >= MIN_DIGITS && uppercase >= MIN_UPPERCASE && lowercase >= MIN_LOWERCASE && special_chars >= MIN_SPECIAL_CHARS) {
        printf("Password is valid\n");
    } else {
        printf("Password is invalid\n");
    }

    return 0;
}