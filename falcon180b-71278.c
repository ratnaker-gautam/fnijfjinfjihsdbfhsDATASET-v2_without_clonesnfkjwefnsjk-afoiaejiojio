//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PASSWORD_LENGTH 32
#define MAX_PASSWORD_ATTEMPTS 100

// Function to generate a random character from the given set
char random_character(char *set) {
    int length = strlen(set);
    return set[rand() % length];
}

// Function to generate a random password
char *generate_password(int length, char *character_set) {
    char *password = (char *) malloc(length + 1);
    if (password == NULL) {
        printf("Error: Unable to allocate memory.\n");
        exit(1);
    }

    for (int i = 0; i < length; i++) {
        password[i] = random_character(character_set);
    }
    password[length] = '\0';

    return password;
}

// Function to check if a password meets the complexity requirements
int check_password_complexity(char *password) {
    int has_uppercase = 0;
    int has_lowercase = 0;
    int has_number = 0;
    int has_special_character = 0;

    for (int i = 0; i < strlen(password); i++) {
        if (isupper(password[i])) {
            has_uppercase = 1;
        } else if (islower(password[i])) {
            has_lowercase = 1;
        } else if (isdigit(password[i])) {
            has_number = 1;
        } else {
            has_special_character = 1;
        }
    }

    if (has_uppercase && has_lowercase && has_number && has_special_character) {
        return 1;
    } else {
        return 0;
    }
}

// Function to prompt the user for a password and check its complexity
char *get_password_from_user() {
    char password[MAX_PASSWORD_LENGTH];
    int length = 0;

    printf("Enter a password: ");
    fgets(password, MAX_PASSWORD_LENGTH, stdin);
    length = strlen(password);

    if (check_password_complexity(password)) {
        return strdup(password);
    } else {
        printf("Error: Password must contain at least one uppercase letter, one lowercase letter, one number, and one special character.\n");
        return NULL;
    }
}

// Function to generate a secure password
char *generate_secure_password(int length, char *character_set) {
    char *password = NULL;
    int attempts = 0;

    while (attempts < MAX_PASSWORD_ATTEMPTS) {
        password = generate_password(length, character_set);
        if (check_password_complexity(password)) {
            break;
        } else {
            free(password);
            attempts++;
        }
    }

    if (password == NULL) {
        printf("Error: Unable to generate a secure password.\n");
        exit(1);
    }

    return password;
}

int main() {
    char *password = NULL;
    char character_set[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";

    // Prompt the user for a password
    password = get_password_from_user();

    // Generate a secure password if the user's password is not complex enough
    if (password == NULL) {
        password = generate_secure_password(16, character_set);
    }

    printf("Your secure password is: %s\n", password);
    free(password);

    return 0;
}