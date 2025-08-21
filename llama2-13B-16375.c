//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_MIN_LEN 8
#define PASSWORD_MAX_LEN 20

typedef struct {
    char *password;
    int len;
} password_t;

#define MAX_USERS 10

password_t user_passwords[MAX_USERS];
int num_users = 0;

void register_user(char *password) {
    if (num_users < MAX_USERS) {
        user_passwords[num_users].password = password;
        user_passwords[num_users].len = strlen(password);
        num_users++;
    }
}

void login_user(char *password) {
    int i;
    for (i = 0; i < num_users; i++) {
        if (strcmp(user_passwords[i].password, password) == 0) {
            printf("Logged in as %s\n", user_passwords[i].password);
            return;
        }
    }
    printf("Invalid password\n");
}

void generate_password() {
    int len = PASSWORD_MIN_LEN + (rand() % (PASSWORD_MAX_LEN - PASSWORD_MIN_LEN));
    char password[len];
    for (int i = 0; i < len; i++) {
        password[i] = 'a' + (rand() % 26);
    }
    register_user(password);
}

int main() {
    srand(time(NULL));

    // Register some users
    generate_password();
    generate_password();
    generate_password();

    // Login as a user
    char password[] = "hello";
    login_user(password);

    // Generate a new password for a user
    int user_id = rand() % num_users;
    char *new_password = user_passwords[user_id].password;
    generate_password();

    // Login as the user with the new password
    login_user(new_password);

    return 0;
}