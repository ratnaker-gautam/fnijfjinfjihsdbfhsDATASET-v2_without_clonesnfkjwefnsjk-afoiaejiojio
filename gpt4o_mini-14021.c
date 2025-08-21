//GPT-4o-mini DATASET v1.0 Category: Password Strength Checker ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define PASSWORD_MAX_LENGTH 100

// Declaration of function prototypes
int check_length(char *password);
int check_lowercase(char *password);
int check_uppercase(char *password);
int check_digits(char *password);
int check_special_chars(char *password);
void print_strength(int score);

int main() {
    char password[PASSWORD_MAX_LENGTH];

    printf("Welcome to the Password Strength Checker 3000!\n");
    printf("Your password's strength will determine your internet safety.\n");
    printf("Remember: A weak password is like a pizza with no toppings - nobody wants it!\n");
    printf("Please enter your secret password (max %d characters): ", PASSWORD_MAX_LENGTH - 1);
    
    fgets(password, PASSWORD_MAX_LENGTH, stdin);
    password[strcspn(password, "\n")] = 0; // Remove trailing newline

    printf("\nEvaluating your password...\n");

    // Checking various strength criteria
    int score = 0;

    score += check_length(password);
    score += check_lowercase(password);
    score += check_uppercase(password);
    score += check_digits(password);
    score += check_special_chars(password);

    print_strength(score);
    
    printf("Remember, even the strongest password can’t protect you from your cat! 🐱\n");
    return 0;
}

int check_length(char *password) {
    if (strlen(password) < 8) {
        printf("Your password is too short. It needs a bit more length, like your favorite TV series!\n");
        return 0; // Poor length score
    }
    printf("Your password has a decent length. It's not just a tweet!\n");
    return 1; // Good length score
}

int check_lowercase(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (islower(password[i])) {
            printf("Your password has lowercase letters! Yay, you know the alphabet!\n");
            return 1; // Lowercase present
        }
    }
    printf("Uh-oh! Your password is lacking lowercase letters. It’s like a superhero with no secret identity!\n");
    return 0; // No lowercase letters
}

int check_uppercase(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isupper(password[i])) {
            printf("Whoa! Your password has uppercase letters! You really mean business, don’t you?\n");
            return 1; // Uppercase present
        }
    }
    printf("Alas! Your password has no uppercase letters, it’s just hibernating!\n");
    return 0; // No uppercase letters
}

int check_digits(char *password) {
    for (int i = 0; password[i] != '\0'; i++) {
        if (isdigit(password[i])) {
            printf("Ding ding! Your password contains numbers. Nice, you love math!\n");
            return 1; // Digits present
        }
    }
    printf("Oh no! No digits in your password. It’s a mathematical disaster!\n");
    return 0; // No digits
}

int check_special_chars(char *password) {
    const char *special_chars = "!@#$%^&*()_+-=[]{}|;':\",.<>?/";
    for (int i = 0; password[i] != '\0'; i++) {
        if (strchr(special_chars, password[i]) != NULL) {
            printf("Your password is out of this world with special characters! Very fancy!\n");
            return 1; // Special chars present
        }
    }
    printf("Looks like your password is plain - it needs some pizzazz!\n");
    return 0; // No special characters
}

void print_strength(int score) {
    if (score == 5) {
        printf("Your password is Ironman level strong! You can save the world with it!\n");
    } else if (score == 4) {
        printf("Your password is almost superhero level! Just a couple of tweaks and you'll be good!\n");
    } else if (score == 3) {
        printf("Your password is like a cat: somewhat cute but still needs to step up its game!\n");
    } else if (score == 2) {
        printf("Your password is like an old car - it runs, but it's not very reliable...\n");
    } else if (score <= 1) {
        printf("Oh dear! Your password is as weak as a soggy noodle. Time for a serious upgrade!\n");
    }
}