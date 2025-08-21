//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: random
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_LENGTH 100

int main() {
    char password[MAX_LENGTH];
    int length, i;
    
    printf("Enter password: ");
    fgets(password, MAX_LENGTH, stdin);
    length = strlen(password);
    
    // Check for special characters
    int has_special = 0;
    for (i = 0; i < length; i++) {
        if (!isalnum(password[i])) {
            has_special = 1;
            break;
        }
    }
    
    // Check for uppercase letters
    int has_uppercase = 0;
    for (i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
            break;
        }
    }
    
    // Check for lowercase letters
    int has_lowercase = 0;
    for (i = 0; i < length; i++) {
        if (islower(password[i])) {
            has_lowercase = 1;
            break;
        }
    }
    
    // Check for numbers
    int has_numbers = 0;
    for (i = 0; i < length; i++) {
        if (isdigit(password[i])) {
            has_numbers = 1;
            break;
        }
    }
    
    // Check for length
    if (length < 8) {
        printf("Password is too short.\n");
        return 1;
    }
    
    // Determine password strength
    int strength = 0;
    if (has_special) {
        strength++;
    }
    if (has_uppercase) {
        strength++;
    }
    if (has_lowercase) {
        strength++;
    }
    if (has_numbers) {
        strength++;
    }
    
    switch (strength) {
        case 0:
            printf("Very Weak\n");
            break;
        case 1:
            printf("Weak\n");
            break;
        case 2:
            printf("Moderate\n");
            break;
        case 3:
            printf("Strong\n");
            break;
        case 4:
            printf("Very Strong\n");
            break;
    }
    
    return 0;
}