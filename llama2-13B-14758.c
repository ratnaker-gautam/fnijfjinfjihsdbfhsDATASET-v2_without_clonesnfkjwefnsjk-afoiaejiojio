//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_USERS 100

typedef struct {
    char name[50];
    char password[PASSWORD_LENGTH];
} user_t;

user_t users[MAX_USERS];
int num_users = 0;

void add_user(char *name, char *password) {
    if (num_users >= MAX_USERS) {
        printf("Error: Maximum number of users reached\n");
        return;
    }

    strcpy(users[num_users].name, name);
    strcpy(users[num_users].password, password);
    num_users++;
}

void check_password(char *username, char *password) {
    int i;

    for (i = 0; i < num_users; i++) {
        if (strcmp(username, users[i].name) == 0) {
            if (strcmp(password, users[i].password) == 0) {
                printf("Password correct\n");
                return;
            } else {
                printf("Password incorrect\n");
                return;
            }
        }
    }

    printf("User not found\n");
}

int main() {
    srand(time(NULL));

    add_user("Alice", "alice123");
    add_user("Bob", "bob123");
    add_user("Charlie", "charlie123");

    check_password("Alice", "alice123");
    check_password("Bob", "bob123");
    check_password("Charlie", "charlie123");

    return 0;
}