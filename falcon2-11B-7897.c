//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

int main() {
    char password[100];
    printf("Enter a password: ");
    fgets(password, sizeof(password), stdin);
    password[strcspn(password, "\n")] = '\0'; // Remove newline character
    int min_length = 8;
    int num_uppercase = 0;
    int num_lowercase = 0;
    int num_digits = 0;
    int num_special_characters = 0;
    int num_repeating_characters = 0;
    
    for (int i = 0; password[i]!= '\0'; i++) {
        if (isupper(password[i])) {
            num_uppercase++;
        } else if (islower(password[i])) {
            num_lowercase++;
        } else if (isdigit(password[i])) {
            num_digits++;
        } else if (isalnum(password[i])) {
            if (!isdigit(password[i]) &&!islower(password[i]) &&!isupper(password[i])) {
                num_special_characters++;
            }
        } else {
            if (strchr(password, password[i])!= NULL) {
                num_repeating_characters++;
            }
        }
    }
    
    if (strlen(password) >= min_length) {
        if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_special_characters >= 1) {
            if (num_repeating_characters == 0) {
                printf("%d%%\n", 100);
            } else {
                printf("%d%%\n", 95);
            }
        } else if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_special_characters == 0) {
            printf("%d%%\n", 90);
        } else if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_repeating_characters >= 1) {
            printf("%d%%\n", 80);
        } else if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_repeating_characters == 0) {
            printf("%d%%\n", 75);
        } else if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_special_characters == 0) {
            printf("%d%%\n", 70);
        } else if (num_uppercase >= 1 && num_lowercase >= 1 && num_digits >= 1 && num_repeating_characters >= 1 && num_special_characters >= 1) {
            printf("%d%%\n", 60);
        } else {
            printf("%d%%\n", 50);
        }
    } else {
        printf("Password must be at least %d characters long.\n", min_length);
    }
    
    return 0;
}