//Falcon-180B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100

typedef struct {
    char service[50];
    char username[50];
    char password[100];
} password_t;

void add_password(password_t passwords[], int num_passwords, char* service, char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].service, service);
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

void display_passwords(password_t passwords[], int num_passwords) {
    printf("Service\tUsername\tPassword\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s\t%s\t%s\n", passwords[i].service, passwords[i].username, passwords[i].password);
    }
}

void search_password(password_t passwords[], int num_passwords, char* service) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].service, service) == 0) {
            printf("Service: %s\n", passwords[i].service);
            printf("Username: %s\n", passwords[i].username);
            printf("Password: %s\n", passwords[i].password);
        }
    }
}

int main() {
    password_t passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    add_password(passwords, num_passwords, "Gmail", "johndoe@gmail.com", "password123");
    add_password(passwords, num_passwords, "Facebook", "johndoe", "password456");

    display_passwords(passwords, num_passwords);

    search_password(passwords, num_passwords, "Gmail");

    return 0;
}