//Falcon-180B DATASET v1.0 Category: Password management ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 64

typedef struct {
    char service[64];
    char username[64];
    char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* service, char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strncpy(passwords[num_passwords].service, service, 64);
    strncpy(passwords[num_passwords].username, username, 64);
    strncpy(passwords[num_passwords].password, password, MAX_PASSWORD_LENGTH);

    num_passwords++;
}

void delete_password(int index) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index.\n");
        return;
    }

    num_passwords--;

    for (int i = index; i < num_passwords; i++) {
        strncpy(passwords[i].service, passwords[i+1].service, 64);
        strncpy(passwords[i].username, passwords[i+1].username, 64);
        strncpy(passwords[i].password, passwords[i+1].password, MAX_PASSWORD_LENGTH);
    }
}

void change_password(int index, char* new_password) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index.\n");
        return;
    }

    strncpy(passwords[index].password, new_password, MAX_PASSWORD_LENGTH);
}

void display_passwords() {
    printf("Service\tUsername\tPassword\n");

    for (int i = 0; i < num_passwords; i++) {
        printf("%s\t%s\t********\n", passwords[i].service, passwords[i].username);
    }
}

int main() {
    add_password("Gmail", "johndoe@gmail.com", "password123");
    add_password("Facebook", "johndoe", "password456");

    display_passwords();

    delete_password(0);

    display_passwords();

    change_password(0, "newpassword789");

    display_passwords();

    return 0;
}