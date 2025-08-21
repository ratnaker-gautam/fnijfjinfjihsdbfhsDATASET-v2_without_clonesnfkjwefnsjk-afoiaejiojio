//Falcon-180B DATASET v1.0 Category: Password management ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 20

typedef struct {
    char username[50];
    char password[PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

void display_passwords() {
    printf("Passwords:\n");

    for (int i = 0; i < num_passwords; i++) {
        printf("%s : %s\n", passwords[i].username, passwords[i].password);
    }
}

void delete_password(char* username) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            for (int j = i; j < num_passwords - 1; j++) {
                strcpy(passwords[j].username, passwords[j+1].username);
                strcpy(passwords[j].password, passwords[j+1].password);
            }

            num_passwords--;
            break;
        }
    }
}

void change_password(char* username, char* new_password) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            strcpy(passwords[i].password, new_password);
            break;
        }
    }
}

int main() {
    add_password("username1", "password1");
    add_password("username2", "password2");

    display_passwords();

    delete_password("username1");

    display_passwords();

    change_password("username2", "new_password2");

    display_passwords();

    return 0;
}