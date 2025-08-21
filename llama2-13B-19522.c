//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORD_LENGTH 20
#define MAX_USER_NAME_LENGTH 20

// Structure to store user information
typedef struct {
    char name[MAX_USER_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} user_info;

// Function to prompt user for input
void get_user_input(user_info *user) {
    printf("Enter your name: ");
    fgets(user->name, MAX_USER_NAME_LENGTH, stdin);
    printf("Enter your password: ");
    fgets(user->password, MAX_PASSWORD_LENGTH, stdin);
}

// Function to check if the password is correct
int check_password(user_info *user) {
    int i;
    for (i = 0; i < strlen(user->password); i++) {
        if (user->password[i] != '*') {
            break;
        }
    }
    if (i == strlen(user->password)) {
        printf("Password is correct!\n");
        return 1;
    } else {
        printf("Incorrect password. Try again.\n");
        return 0;
    }
}

// Function to display the password
void display_password(user_info *user) {
    int i;
    for (i = 0; i < strlen(user->password); i++) {
        if (user->password[i] == '*') {
            printf("*");
        } else {
            printf("%c", user->password[i]);
        }
    }
}

int main() {
    user_info user;

    // Prompt user for input
    get_user_input(&user);

    // Check if the password is correct
    if (check_password(&user)) {
        // Display the password
        display_password(&user);
    } else {
        printf("Incorrect password. Try again.\n");
    }

    return 0;
}