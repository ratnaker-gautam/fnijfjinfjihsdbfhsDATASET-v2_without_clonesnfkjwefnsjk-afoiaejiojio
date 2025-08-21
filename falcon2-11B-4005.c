//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: puzzling
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main() {
    char password[100];
    printf("Please enter your password: ");
    fgets(password, 100, stdin);
    int len = strlen(password);
    
    if (len < 8) {
        printf("Password too short.\n");
    } else if (len > 16) {
        printf("Password too long.\n");
    } else {
        int count_lowercase = 0;
        int count_uppercase = 0;
        int count_numbers = 0;
        int count_special_chars = 0;
        int min_length = 3;
        
        for (int i = 0; i < len; i++) {
            char c = password[i];
            if (isalpha(c)) {
                if (islower(c)) {
                    count_lowercase++;
                } else {
                    count_uppercase++;
                }
            } else if (isdigit(c)) {
                count_numbers++;
            } else {
                count_special_chars++;
            }
            
            if (count_lowercase < min_length) {
                printf("Password must contain at least %d lowercase letters.\n", min_length);
            } else if (count_uppercase < min_length) {
                printf("Password must contain at least %d uppercase letters.\n", min_length);
            } else if (count_numbers < min_length) {
                printf("Password must contain at least %d numbers.\n", min_length);
            } else if (count_special_chars < min_length) {
                printf("Password must contain at least %d special characters.\n", min_length);
            } else {
                printf("Password is strong.\n");
            }
        }
    }
    
    return 0;
}