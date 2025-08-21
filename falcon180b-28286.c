//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: Cryptic
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

int is_valid_password(char *password) {
    int length = strlen(password);
    if (length < 8 || length > MAX_LENGTH) {
        return 0;
    }
    
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_digit = 0;
    int has_special = 0;
    
    for (int i = 0; i < length; i++) {
        char c = tolower(password[i]);
        if (isalpha(c)) {
            if (isupper(c)) {
                has_uppercase = 1;
            } else {
                has_lowercase = 1;
            }
        } else if (isdigit(c)) {
            has_digit = 1;
        } else if (c == '!' || c == '@' || c == '#' || c == '$' || c == '%' || c == '^' || c == '&' || c == '*') {
            has_special = 1;
        }
    }
    
    if (!has_uppercase ||!has_lowercase ||!has_digit ||!has_special) {
        return 0;
    }
    
    return 1;
}

int main() {
    char password[MAX_LENGTH];
    printf("Enter your password: ");
    scanf("%s", password);
    
    if (is_valid_password(password)) {
        printf("Your password is strong.\n");
    } else {
        printf("Your password is weak.\n");
    }
    
    return 0;
}