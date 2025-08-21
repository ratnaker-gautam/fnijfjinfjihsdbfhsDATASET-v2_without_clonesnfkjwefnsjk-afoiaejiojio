//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_USER_NAME_LENGTH 50
#define MAX_PASSWORD_LENGTH 50
#define MAX_PASSWORD_ATTEMPTS 3

typedef struct {
    char username[MAX_USER_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int attempts;
} user;

void init_user(user *u) {
    memset(u->username, 0, MAX_USER_NAME_LENGTH);
    memset(u->password, 0, MAX_PASSWORD_LENGTH);
    u->attempts = 0;
}

int authenticate_user(user *u) {
    if (u->attempts >= MAX_PASSWORD_ATTEMPTS) {
        return 0;
    }
    char input[MAX_PASSWORD_LENGTH];
    printf("Enter password for user %s: ", u->username);
    scanf("%s", input);
    if (strcmp(input, u->password) == 0) {
        return 1;
    } else {
        u->attempts++;
        return 0;
    }
}

void main() {
    int num_users;
    printf("Enter number of users: ");
    scanf("%d", &num_users);
    user users[num_users];
    for (int i = 0; i < num_users; i++) {
        printf("Enter username for user %d: ", i+1);
        scanf("%s", users[i].username);
        printf("Enter password for user %s: ", users[i].username);
        scanf("%s", users[i].password);
    }
    int num_attempts = 0;
    int num_successful_attempts = 0;
    int num_unsuccessful_attempts = 0;
    int num_locked_users = 0;
    while (1) {
        printf("\nEnter username: ");
        scanf("%s", users[0].username);
        if (strcmp(users[0].username, "exit") == 0) {
            break;
        }
        if (authenticate_user(&users[0]) == 1) {
            num_successful_attempts++;
        } else {
            num_unsuccessful_attempts++;
            if (users[0].attempts >= MAX_PASSWORD_ATTEMPTS) {
                num_locked_users++;
            }
        }
        num_attempts++;
    }
    printf("\nTotal attempts: %d\n", num_attempts);
    printf("Successful attempts: %d\n", num_successful_attempts);
    printf("Unsuccessful attempts: %d\n", num_unsuccessful_attempts);
    printf("Locked users: %d\n", num_locked_users);
}