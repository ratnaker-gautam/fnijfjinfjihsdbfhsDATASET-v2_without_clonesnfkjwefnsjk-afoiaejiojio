//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define PASSWORD_MIN_LENGTH 10
#define PASSWORD_MAX_LENGTH 50
#define NUM_OF_ATTEMPTS 3

typedef struct {
    char *password;
    int attempts;
} user_info_t;

user_info_t users[5];

void init_users(void) {
    int i;

    for (i = 0; i < 5; i++) {
        users[i].password = NULL;
        users[i].attempts = 0;
    }
}

void add_user(char *password) {
    int i;

    for (i = 0; i < 5; i++) {
        if (users[i].password == NULL) {
            users[i].password = password;
            users[i].attempts = 0;
            break;
        }
    }
}

void login(char *password) {
    int i;

    for (i = 0; i < 5; i++) {
        if (strcmp(password, users[i].password) == 0) {
            users[i].attempts = 0;
            break;
        }
    }
}

void logout(int index) {
    users[index].password = NULL;
}

void check_password(char *password) {
    int i;

    for (i = 0; i < 5; i++) {
        if (strcmp(password, users[i].password) == 0) {
            users[i].attempts++;
            if (users[i].attempts >= NUM_OF_ATTEMPTS) {
                users[i].password = NULL;
            }
            break;
        }
    }
}

int main(void) {
    srand(time(NULL));

    init_users();

    char password[PASSWORD_MAX_LENGTH];
    int attempts;

    do {
        printf("Enter your password: ");
        fgets(password, PASSWORD_MAX_LENGTH, stdin);

        attempts = 0;

        for (int i = 0; i < 5; i++) {
            check_password(password);
            if (users[i].password != NULL) {
                break;
            }
            attempts++;
        }

        if (attempts >= NUM_OF_ATTEMPTS) {
            printf("Incorrect password. Access denied.\n");
        } else {
            printf("Access granted.\n");
        }
    } while (attempts < NUM_OF_ATTEMPTS);

    return 0;
}