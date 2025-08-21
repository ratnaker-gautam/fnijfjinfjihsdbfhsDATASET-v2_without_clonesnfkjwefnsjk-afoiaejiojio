//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MIN_PASSWORD_LENGTH 6
#define MAX_LOWER_CASE 1
#define MAX_UPPER_CASE 1
#define MAX_NUMBER 1
#define MAX_SPECIAL_CHAR 1

int main() {
    char password[100];
    
    printf("Enter your password: ");
    fgets(password, sizeof(password), stdin);
    
    int length = strlen(password);
    
    if (length < MIN_PASSWORD_LENGTH) {
        printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
        return 0;
    }
    
    int lower_case = 0;
    int upper_case = 0;
    int number = 0;
    int special_char = 0;
    
    for (int i = 0; i < length; i++) {
        char c = password[i];
        
        if (isalpha(c)) {
            if (islower(c)) {
                lower_case++;
            } else if (isupper(c)) {
                upper_case++;
            }
        } else if (isdigit(c)) {
            number++;
        } else {
            special_char++;
        }
    }
    
    if (lower_case > MAX_LOWER_CASE || upper_case > MAX_UPPER_CASE || number > MAX_NUMBER || special_char > MAX_SPECIAL_CHAR) {
        printf("Password must contain at most %d lower-case letters, %d upper-case letters, %d numbers, and %d special characters.\n",
               MAX_LOWER_CASE, MAX_UPPER_CASE, MAX_NUMBER, MAX_SPECIAL_CHAR);
    } else {
        printf("Password strength: %s\n", (length >= MIN_PASSWORD_LENGTH)? "Strong" : "Weak");
    }
    
    return 0;
}