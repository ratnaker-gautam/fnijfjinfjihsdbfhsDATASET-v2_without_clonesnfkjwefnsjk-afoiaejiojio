//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: synchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define PASSWORD_MIN_LENGTH 12
#define PASSWORD_MAX_LENGTH 1024

typedef struct {
    char *username;
    char *password;
    int password_age;
} user_info;

user_info users[5];
int num_users = 0;

void init_users() {
    users[num_users].username = "user1";
    users[num_users].password = "password1";
    users[num_users].password_age = 0;
    num_users++;

    users[num_users].username = "user2";
    users[num_users].password = "password2";
    users[num_users].password_age = 0;
    num_users++;
}

void add_user(char *username, char *password) {
    if (num_users >= sizeof(users) / sizeof(users[0])) {
        printf("Error: Too many users! Maximum number of users is %d.\n", sizeof(users) / sizeof(users[0]));
        return;
    }

    users[num_users].username = username;
    users[num_users].password = password;
    users[num_users].password_age = 0;
    num_users++;
}

void change_password(int index, char *new_password) {
    if (index >= num_users) {
        printf("Error: Invalid index %d. Maximum number of users is %d.\n", index, num_users);
        return;
    }

    users[index].password = new_password;
}

void check_password(int index, char *password) {
    if (index >= num_users) {
        printf("Error: Invalid index %d. Maximum number of users is %d.\n", index, num_users);
        return;
    }

    if (strcmp(users[index].password, password) == 0) {
        printf("Password correct! Username: %s\n", users[index].username);
    } else {
        printf("Password incorrect. Try again!\n");
    }
}

void logout() {
    num_users = 0;
}

int main() {
    srand(time(NULL));
    init_users();

    char password[PASSWORD_MAX_LENGTH];
    printf("Enter your password: ");
    fgets(password, PASSWORD_MAX_LENGTH, stdin);

    int index = 0;
    for (int i = 0; i < num_users; i++) {
        if (strcmp(users[i].password, password) == 0) {
            index = i;
            break;
        }
    }

    if (index == num_users) {
        printf("Invalid password. Try again!\n");
    } else {
        printf("Welcome, %s!\n", users[index].username);
        change_password(index, password);
    }

    logout();

    return 0;
}