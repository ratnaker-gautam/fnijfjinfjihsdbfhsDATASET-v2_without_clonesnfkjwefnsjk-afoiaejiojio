//Falcon2-11B DATASET v1.0 Category: Password management ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char password[100];
    char user[100];
} User;

User users[100];
int num_users = 0;

void add_user() {
    char user_input[100], password_input[100];
    printf("Enter a user name: ");
    fgets(user_input, sizeof(user_input), stdin);
    user_input[strcspn(user_input, "\n")] = '\0';
    printf("Enter a password: ");
    fgets(password_input, sizeof(password_input), stdin);
    password_input[strcspn(password_input, "\n")] = '\0';
    User new_user;
    strcpy(new_user.user, user_input);
    strcpy(new_user.password, password_input);
    users[num_users++] = new_user;
}

void delete_user(int index) {
    if (index < num_users) {
        for (int i = index; i < num_users - 1; i++) {
            users[i] = users[i + 1];
        }
        num_users--;
    }
}

void list_users() {
    printf("Users:\n");
    for (int i = 0; i < num_users; i++) {
        printf("%s - %s\n", users[i].user, users[i].password);
    }
}

void set_user_password(int index, char* new_password) {
    if (index < num_users) {
        users[index].password[0] = '\0';
        strcpy(users[index].password, new_password);
    }
}

void check_user_password(int index, char* password) {
    if (index < num_users) {
        if (strcmp(users[index].password, password) == 0) {
            printf("Password is correct.\n");
        } else {
            printf("Password is incorrect.\n");
        }
    } else {
        printf("User not found.\n");
    }
}

int main() {
    add_user();
    add_user();
    delete_user(1);
    list_users();
    set_user_password(0, "new_password");
    check_user_password(0, "new_password");
    return 0;
}