//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORD_LENGTH 100

// Act I: The Prelude to Strength
void display_intro() {
    printf("Enter, gentle user, to this realm of caution,\n");
    printf("Where passwords dwell, in whispers and in shouts,\n");
    printf("A humble quest awaits thy noble heart,\n");
    printf("To measure strength, and thus, secure thy dreams.\n");
}

// Act II: The Heart of Validation
int validate_password(const char *password) {
    int length = strlen(password);
    int has_upper = 0, has_lower = 0, has_digit = 0, has_special = 0;
    
    // The length be a matter of great importance
    if (length < 8) {
        printf("A password must be of at least eight characters long.\n");
        return 0; // Weak
    }

    // The fabled checks of righteousness
    for (int i = 0; i < length; i++) {
        if (isupper(password[i])) has_upper = 1;
        else if (islower(password[i])) has_lower = 1;
        else if (isdigit(password[i])) has_digit = 1;
        else if (ispunct(password[i])) has_special = 1;
    }

    // Assembling the strength of the password
    return has_upper + has_lower + has_digit + has_special;
}

// Act III: The Judgment of Strength
void evaluate_strength(int strength) {
    printf("Alas, the verdict is laid upon this shield:\n");

    if (strength == 1) {
        printf("The password be weak! A fate most dire awaits!\n");
    } else if (strength == 2) {
        printf("The password be fair, yet not unsworn to peril!\n");
    } else if (strength == 3) {
        printf("A strong password, thou tread upon safer ground!\n");
    } else if (strength == 4) {
        printf("A fortress of code! Thou art most protected!\n");
    } else {
        printf("Verily, the strength is beyond measure!\n");
    }
}

// Act IV: The Climax
int main() {
    char password[MAX_PASSWORD_LENGTH];
    
    display_intro(); // The call to the stage

    printf("Pray, bestow upon us thy password: ");
    fgets(password, sizeof(password), stdin); // Eagerly waiting

    // Remove the newline character, if present
    password[strcspn(password, "\n")] = 0;

    // The mighty validation approached
    int strength = validate_password(password);
    
    if (strength > 0) {
        evaluate_strength(strength); // The final judgment
    }

    printf("Exit the realm, and guard thy secrets well!\n");
    return 0; // A curtain closes upon this tale
}