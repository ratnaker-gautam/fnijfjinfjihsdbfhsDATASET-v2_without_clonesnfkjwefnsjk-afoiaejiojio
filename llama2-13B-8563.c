//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ncurses.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password_info {
    char *username;
    char *password;
    int attempts;
};

struct password_info passwords[MAX_PASSWORDS];
int current_password = 0;

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = (char *)malloc(20 * sizeof(char));
        passwords[i].password = (char *)malloc(20 * sizeof(char));
        passwords[i].attempts = 0;
    }
}

void add_password(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            passwords[i].password = password;
            passwords[i].attempts = 0;
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached\n");
    }
}

void login(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            if (strcmp(passwords[i].password, password) == 0) {
                printf("Login successful\n");
                return;
            } else {
                passwords[i].attempts++;
                if (passwords[i].attempts >= MAX_ATTEMPTS) {
                    printf("Login failed, too many attempts\n");
                    return;
                }
            }
        }
    }
    printf("Username or password incorrect\n");
}

void password_menu() {
    int choice;
    char *username;
    char *password;

    clear();
    printf("Password Management Menu\n");
    printf("1. Add New Password\n");
    printf("2. Login\n");
    printf("3. View Passwords\n");
    printf("4. Change Password\n");
    printf("5. Exit\n");

    scanf("%d", &choice);

    switch (choice) {
    case 1:
        printf("Enter username: ");
        scanf("%s", username);
        printf("Enter password: ");
        scanf("%s", password);
        add_password(username, password);
        password_menu();
        break;
    case 2:
        printf("Enter username: ");
        scanf("%s", username);
        login(username, password);
        break;
    case 3:
        printf("Passwords:\n");
        for (int i = 0; i < MAX_PASSWORDS; i++) {
            printf("%d. %s (%d attempts)\n", i + 1, passwords[i].username, passwords[i].attempts);
        }
        password_menu();
        break;
    case 4:
        printf("Enter username: ");
        scanf("%s", username);
        printf("New password: ");
        scanf("%s", password);
        passwords[current_password].password = password;
        passwords[current_password].attempts = 0;
        current_password = (current_password + 1) % MAX_PASSWORDS;
        password_menu();
        break;
    case 5:
        exit(0);
        break;
    }
}

int main() {
    init_passwords();
    password_menu();
    return 0;
}