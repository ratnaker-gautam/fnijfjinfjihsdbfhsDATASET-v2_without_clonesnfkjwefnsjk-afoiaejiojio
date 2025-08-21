//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define PASSWORD_MIN_LEN 10
#define PASSWORD_MAX_LEN 20

// Structure to store user information
typedef struct {
    char name[50];
    char password[50];
} user_info;

// Function to generate a random password
void generate_password(user_info *user) {
    int i, j;
    char password[50];

    // Generate a random password
    for (i = 0; i < PASSWORD_MAX_LEN; i++) {
        password[i] = 'a' + (rand() % 26);
    }

    // Add some special characters
    for (j = 0; j < 5; j++) {
        password[rand() % PASSWORD_MAX_LEN] = '.';
    }

    // Copy the generated password to the user structure
    strcpy(user->password, password);
}

// Function to check if the password is strong enough
int check_password_strength(const char *password) {
    int i, j;
    int score = 0;

    // Check for length
    if (strlen(password) < PASSWORD_MIN_LEN) {
        score += 5;
    } else if (strlen(password) > PASSWORD_MAX_LEN) {
        score += 10;
    }

    // Check for special characters
    for (i = 0; i < strlen(password); i++) {
        if (isalnum(password[i]) == 0) {
            score += 5;
        }
    }

    // Check for repetition
    for (j = 0; j < strlen(password) - 1; j++) {
        if (password[j] == password[j + 1]) {
            score += 5;
            break;
        }
    }

    return score;
}

int main() {
    user_info user;

    // Prompt the user for their name and password
    printf("Enter your name: ");
    fgets(user.name, 50, stdin);
    printf("Enter your password: ");
    fgets(user.password, 50, stdin);

    // Generate a random password and display it
    generate_password(&user);
    printf("Your random password is: %s\n", user.password);

    // Check the password strength and display the result
    int strength = check_password_strength(user.password);
    printf("Your password strength is %d out of 25\n", strength);

    return 0;
}