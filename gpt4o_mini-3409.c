//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void checkPasswordStrength(char *password) {
    int length = strlen(password);
    int hasUpper = 0, hasLower = 0, hasDigit = 0, hasSpecial = 0;
    
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            hasUpper = 1;
        } else if (islower(password[i])) {
            hasLower = 1;
        } else if (isdigit(password[i])) {
            hasDigit = 1;
        } else {
            hasSpecial = 1;
        }
    }
    
    if (length < 6) {
        printf("Alas! Thy password is too brief! ‘Tis but weak like a fragile flower!\n");
    } else if (length >= 6 && length <= 10) {
        if (hasUpper && hasLower && hasDigit) {
            printf("Aye! Thy password hath strength, yet canst be more stout, like brave Romeo!\n");
        } else {
            printf("Thy password is but average, fluttering like a timid dove.\n");
        }
    } else {
        if (hasUpper && hasLower && hasDigit && hasSpecial) {
            printf("Behold! Thy password shines like a thousand suns! Strong and secure.\n");
        } else {
            printf("Alack! Though lengthy, thy password lacks the essence of true strength.\n");
        }
    }
}

int main() {
    char password[100];
    
    printf("Enter thy password, O fair maiden or valiant knight:\n");
    fgets(password, sizeof(password), stdin);
    
    // Remove trailing newline character
    password[strcspn(password, "\n")] = 0;

    checkPasswordStrength(password);

    return 0;
}