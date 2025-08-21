//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: ultraprecise
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 64
#define MIN_PASSWORD_LENGTH 8
#define MIN_NUM_DIGITS 1
#define MIN_NUM_UPPERCASE 1
#define MIN_NUM_LOWERCASE 1
#define MIN_NUM_SPECIAL_CHARS 1

int main() {
    char password[MAX_PASSWORD_LENGTH + 1] = {0};
    int num_digits = 0, num_uppercase = 0, num_lowercase = 0, num_special_chars = 0;
    int i, j;
    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH + 1, stdin);
    int password_length = strlen(password);
    if (password_length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }
    for (i = 0; i < password_length; i++) {
        if (isdigit(password[i])) {
            num_digits++;
        } else if (isupper(password[i])) {
            num_uppercase++;
        } else if (islower(password[i])) {
            num_lowercase++;
        } else if (isalpha(password[i]) || isdigit(password[i])) {
            num_special_chars++;
        }
    }
    if (num_digits < MIN_NUM_DIGITS) {
        printf("Password must contain at least %d digits.\n", MIN_NUM_DIGITS);
        return 1;
    }
    if (num_uppercase < MIN_NUM_UPPERCASE) {
        printf("Password must contain at least %d uppercase letters.\n", MIN_NUM_UPPERCASE);
        return 1;
    }
    if (num_lowercase < MIN_NUM_LOWERCASE) {
        printf("Password must contain at least %d lowercase letters.\n", MIN_NUM_LOWERCASE);
        return 1;
    }
    if (num_special_chars < MIN_NUM_SPECIAL_CHARS) {
        printf("Password must contain at least %d special characters.\n", MIN_NUM_SPECIAL_CHARS);
        return 1;
    }
    printf("Password strength: %s\n", (num_digits >= 3 && num_uppercase >= 3 && num_lowercase >= 3 && num_special_chars >= 3)? "Very Strong" : "Strong");
    return 0;
}