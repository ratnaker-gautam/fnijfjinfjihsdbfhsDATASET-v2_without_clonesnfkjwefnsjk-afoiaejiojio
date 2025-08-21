//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: irregular
#include <stdio.h>
#include <ctype.h>
#include <string.h>

#define MIN_PASSWORD_LENGTH 8
#define MIN_UPPERCASE_COUNT 1
#define MIN_LOWERCASE_COUNT 1
#define MIN_DIGIT_COUNT 1
#define MIN_SPECIAL_CHAR_COUNT 1

int main() {
    char password[100];
    
    // Prompt the user to enter a password
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove the newline character from the input
    password[strcspn(password, "\n")] = '\0';
    
    // Check the strength of the password
    int upper_count = 0;
    int lower_count = 0;
    int digit_count = 0;
    int special_char_count = 0;
    int length = strlen(password);
    
    // Check for minimum length
    if (length < MIN_PASSWORD_LENGTH) {
        printf("Error: Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 1;
    }
    
    // Check for minimum number of uppercase letters
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            upper_count++;
        }
    }
    if (upper_count < MIN_UPPERCASE_COUNT) {
        printf("Warning: Password should contain at least %d uppercase letters.\n", MIN_UPPERCASE_COUNT);
    }
    
    // Check for minimum number of lowercase letters
    for (int i = 0; i < length; i++) {
        if (islower(password[i])) {
            lower_count++;
        }
    }
    if (lower_count < MIN_LOWERCASE_COUNT) {
        printf("Warning: Password should contain at least %d lowercase letters.\n", MIN_LOWERCASE_COUNT);
    }
    
    // Check for minimum number of digits
    for (int i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            digit_count++;
        }
    }
    if (digit_count < MIN_DIGIT_COUNT) {
        printf("Warning: Password should contain at least %d digits.\n", MIN_DIGIT_COUNT);
    }
    
    // Check for minimum number of special characters
    for (int i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            special_char_count++;
        }
    }
    if (special_char_count < MIN_SPECIAL_CHAR_COUNT) {
        printf("Warning: Password should contain at least %d special characters.\n", MIN_SPECIAL_CHAR_COUNT);
    }
    
    // Check for all criteria being met
    if (upper_count >= MIN_UPPERCASE_COUNT && lower_count >= MIN_LOWERCASE_COUNT && digit_count >= MIN_DIGIT_COUNT && special_char_count >= MIN_SPECIAL_CHAR_COUNT) {
        printf("Success: Password is strong.\n");
    }
    
    return 0;
}