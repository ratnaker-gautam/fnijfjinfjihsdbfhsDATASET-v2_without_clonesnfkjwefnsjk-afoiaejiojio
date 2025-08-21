//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
    int attempts;
};

struct password *passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    passwords[num_passwords] = malloc(sizeof(struct password));
    passwords[num_passwords]->username = username;
    passwords[num_passwords]->password = password;
    passwords[num_passwords]->attempts = 0;
    num_passwords++;
}

int verify_password(char *username, char *password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i]->username, username) == 0 &&
                strcmp(passwords[i]->password, password) == 0) {
            return passwords[i]->attempts;
        }
    }
    return -1;
}

void login(char *username, char *password) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i]->username, username) == 0) {
            if (verify_password(username, password) == 0) {
                printf("Login successful! You have %d remaining attempts.\n", passwords[i]->attempts);
                return;
            } else {
                passwords[i]->attempts++;
                if (passwords[i]->attempts >= MAX_ATTEMPTS) {
                    printf("Login failed! You have exceeded the maximum number of attempts.\n");
                    return;
                }
            }
        }
    }
    printf("Invalid username or password. Please try again.\n");
}

int main() {
    char username[50];
    char password[50];

    printf("Welcome to the password manager!\n");

    while (1) {
        printf("Enter your username: ");
        fgets(username, 50, stdin);
        printf("Enter your password: ");
        fgets(password, 50, stdin);

        login(username, password);
    }

    return 0;
}