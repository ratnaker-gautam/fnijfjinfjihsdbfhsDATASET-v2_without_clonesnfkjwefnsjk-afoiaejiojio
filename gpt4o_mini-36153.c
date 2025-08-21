//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 100

// A wizard's decree for checking the strength of one's password
void check_password_strength(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;

    // Check the attributes of the provided password
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) {
            has_upper = 1;
        } else if (islower(password[i])) {
            has_lower = 1;
        } else if (isdigit(password[i])) {
            has_digit = 1;
        } else if (ispunct(password[i])) {
            has_special = 1;
        }
    }

    // Ellucidating the password's strength
    if (length < 8) {
        printf("Alas, thine password is weak! A true knight must use at least 8 characters.\n");
    } else if (has_upper && has_lower && has_digit && has_special) {
        printf("Behold! Thine password is strong, fit for a king!\n");
    } else if ((has_upper && has_lower) && (has_digit || has_special)) {
        printf("Thou hast a decent password, but it can be fortified with some special glyphs or numbers.\n");
    } else {
        printf("Nay, thine password lacks the strength of a valiant warrior. Choose anew!\n");
    }
}

// The bard’s tale that presents the password strength checker
void tell_tale() {
    printf("Hark! Gather 'round the flickering flame,\n");
    printf("For I shall weave a tale of password fame.\n");
    printf("In a realm of bytes, where secrets dost dwell,\n");
    printf("A captain of code hath a wizardly spell.\n");
    printf("When password is weak, beware the dark knight,\n");
    printf("For he shall plunder, and take away light.\n");
}

int main() {
    char password[MAX_LENGTH];

    tell_tale();
    
    // The wise query for a password from the user
    printf("Enter thy password: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the end if present
    size_t len = strlen(password);
    if (len > 0 && password[len-1] == '\n') {
        password[len-1] = '\0';
    }
    
    // The mighty challenge of checking the password's strength
    check_password_strength(password);
    
    return 0;
}