//Falcon-180B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Too many passwords\n");
        return;
    }
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);
    num_passwords++;
    printf("Password added successfully\n");
}

void remove_password(char *username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            memmove(&passwords[i], &passwords[i + 1], sizeof(Password) * (num_passwords - i - 1));
            num_passwords--;
            printf("Password removed successfully\n");
            return;
        }
    }
    printf("Password not found\n");
}

void list_passwords() {
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%s : %s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    add_password("example.com", "password123");
    add_password("example2.com", "password456");
    list_passwords();
    remove_password("example.com");
    list_passwords();
    return 0;
}