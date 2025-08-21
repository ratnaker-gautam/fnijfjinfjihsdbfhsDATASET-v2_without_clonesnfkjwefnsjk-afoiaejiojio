//Falcon-180B DATASET v1.0 Category: Password management ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

struct password {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
};

void add_password(struct password passwords[], int num_passwords, char* name, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: maximum number of passwords reached.\n");
        return;
    }

    strcpy(passwords[num_passwords].name, name);
    strcpy(passwords[num_passwords].password, password);

    num_passwords++;
}

void delete_password(struct password passwords[], int num_passwords, char* name) {
    int i;

    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            strcpy(passwords[i].name, "");
            strcpy(passwords[i].password, "");
            num_passwords--;
            break;
        }
    }
}

void search_password(struct password passwords[], int num_passwords, char* name) {
    int i;

    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            printf("Password for %s: %s\n", name, passwords[i].password);
            break;
        }
    }
}

void main() {
    struct password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    add_password(passwords, num_passwords, "gmail", "password123");
    add_password(passwords, num_passwords, "facebook", "myfacebookpassword");

    search_password(passwords, num_passwords, "gmail");
    search_password(passwords, num_passwords, "facebook");
    search_password(passwords, num_passwords, "twitter");

    delete_password(passwords, num_passwords, "facebook");

    search_password(passwords, num_passwords, "facebook");

    return 0;
}