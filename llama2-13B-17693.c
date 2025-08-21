//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password information
struct password {
    char *username;
    char *password;
    int attempts;
};

// Function to generate a random password
char *generate_password(int len) {
    static const char alphanum[] = "23456789abcdefghjklmnopqrstuvwxyz";
    char *password = malloc(len * sizeof(char));
    for (int i = 0; i < len; i++) {
        password[i] = alphanum[rand() % (sizeof(alphanum) - 1)];
    }
    return password;
}

// Function to store password information
void add_password(struct password *passwords, int *num_passwords, char *username, char *password) {
    int i;
    for (i = 0; i < *num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            break;
        }
    }
    if (i == *num_passwords) {
        passwords[*num_passwords] = (struct password) {
            .username = username,
            .password = password,
            .attempts = 0
        };
        (*num_passwords)++;
    }
}

// Function to check if password is correct
int check_password(struct password *passwords, int num_passwords, char *username, char *password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            if (strcmp(passwords[i].password, password) == 0) {
                return 1;
            }
        }
    }
    return 0;
}

// Function to display password information
void display_passwords(struct password *passwords, int num_passwords) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%d. %s (%s) attempts: %d\n", i + 1, passwords[i].username, passwords[i].password, passwords[i].attempts);
    }
}

// Function to main password management program
int main() {
    int num_passwords = 0;
    struct password passwords[MAX_PASSWORDS];

    // Add passwords
    add_password(passwords, &num_passwords, "king", "dragonfire");
    add_password(passwords, &num_passwords, "queen", "royalsecret");
    add_password(passwords, &num_passwords, "knight", "swordofjustice");

    // Check password
    int correct = check_password(passwords, num_passwords, "king", "dragonfire");
    if (correct == 1) {
        printf("Correct password! Access granted.\n");
    } else {
        printf("Incorrect password. Access denied.\n");
    }

    // Display passwords
    display_passwords(passwords, num_passwords);

    return 0;
}