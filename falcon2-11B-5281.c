//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // remove trailing newline character
    
    int min_length = 8;
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;
    
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (isalpha(password[i])) {
            has_special = 1;
        }
    }
    
    if (strlen(password) < min_length) {
        printf("Password is too short\n");
        return 1;
    }
    
    if (!has_uppercase &&!has_lowercase &&!has_digit &&!has_special) {
        printf("Password has no special characters\n");
        return 1;
    }
    
    printf("Password strength: ");
    if (has_uppercase && has_lowercase && has_digit && has_special) {
        printf("Strong\n");
    } else if (has_uppercase && has_lowercase && has_digit) {
        printf("Weak\n");
    } else if (has_uppercase && has_lowercase && has_special) {
        printf("Medium\n");
    } else if (has_uppercase && has_digit && has_special) {
        printf("Medium\n");
    } else if (has_lowercase && has_digit && has_special) {
        printf("Medium\n");
    } else if (has_uppercase && has_special) {
        printf("Medium\n");
    } else if (has_lowercase && has_special) {
        printf("Medium\n");
    } else if (has_digit && has_special) {
        printf("Medium\n");
    } else {
        printf("Weak\n");
    }
    
    return 0;
}