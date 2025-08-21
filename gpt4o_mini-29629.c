//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_LENGTH 8
#define MAX_LENGTH 20
#define SPECIAL_CHARS "!@#$%^&*()-_=+[]{}|;:'\",.<>?/~"

void welcome_message() {
    printf("Welcome to the Password Strength Checker 3000!\n");
    printf("Your password's strength is about to get its own review!\n");
    printf("Remember: A strong password is like a good joke—complicated but never too hard to remember!\n\n");
}

int has_upper(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) 
            return 1;
    }
    return 0;
}

int has_lower(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (islower(password[i])) 
            return 1;
    }
    return 0;
}

int has_digit(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (isdigit(password[i])) 
            return 1;
    }
    return 0;
}

int has_special(const char *password) {
    for (int i = 0; i < strlen(password); i++) {
        if (strchr(SPECIAL_CHARS, password[i])) 
            return 1;
    }
    return 0;
}

void check_strength(const char *password) {
    int length = strlen(password);
    int upper = has_upper(password);
    int lower = has_lower(password);
    int digit = has_digit(password);
    int special = has_special(password);

    printf("Analyzing your password: \"%s\"\n", password);
    printf("Length: %d characters | ", length);

    if (length < MIN_LENGTH) {
        printf("You might want to add more characters... it's looking a bit shy. (Too short!)\n");
    } else if (length > MAX_LENGTH) {
        printf("Whoa there, it's getting out of hand! (Too long!)\n");
    } else {
        printf("It's a decent length! (Just right!)\n");
    }

    printf("Uppercase letters: %s | ", upper ? "Found!" : "None. Even the big letters are shy.");
    printf("Lowercase letters: %s | ", lower ? "Found!" : "None. They're taking a nap.");
    printf("Numbers: %s | ", digit ? "Found!" : "Where are the numbers? Are they lost?");
    printf("Special characters: %s\n", special ? "Found!" : "They must have gone off to a party.");

    // Strength Evaluation
    if (length >= MIN_LENGTH && upper && lower && digit && special) {
        printf("Password Strength: STRONG! You could probably fight off a password thief!\n");
    } else if (length >= MIN_LENGTH && ((upper + lower + digit + special) >= 3)) {
        printf("Password Strength: GOOD! It's like a good pair of pants—might not be designer, but it'll do!\n");
    } else if (length >= MIN_LENGTH) {
        printf("Password Strength: WEAK! It's like that one friend who always forgets their wallet—no support!\n");
    } else {
        printf("Password Strength: VERY WEAK! You might as well write 'PASSWORD' on a sticky note!\n");
    }

    printf("Remember: A password is your shield. Make it indestructible like my aunt's fruitcake!\n");
}

int main() {
    welcome_message();

    char password[100];
    
    printf("Please enter your password for analysis: ");
    fgets(password, sizeof(password), stdin);
    
    // Remove newline character from the end of the input string
    password[strcspn(password, "\n")] = 0;

    check_strength(password);

    return 0;
}