//Falcon-180B DATASET v1.0 Category: Password management ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 32

typedef struct {
    char name[64];
    char password[PASSWORD_LENGTH];
    time_t last_updated;
} PasswordEntry;

PasswordEntry passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* name, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: too many passwords.\n");
        return;
    }

    strcpy(passwords[num_passwords].name, name);
    strcpy(passwords[num_passwords].password, password);
    passwords[num_passwords].last_updated = time(NULL);
    num_passwords++;
}

int find_password_index(char* name) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void update_password(char* name, char* new_password) {
    int index = find_password_index(name);
    if (index == -1) {
        printf("Error: password not found.\n");
        return;
    }

    strcpy(passwords[index].password, new_password);
    passwords[index].last_updated = time(NULL);
}

void delete_password(char* name) {
    int index = find_password_index(name);
    if (index == -1) {
        printf("Error: password not found.\n");
        return;
    }

    for (int i = index; i < num_passwords - 1; i++) {
        strcpy(passwords[i].name, passwords[i+1].name);
        strcpy(passwords[i].password, passwords[i+1].password);
        passwords[i].last_updated = passwords[i+1].last_updated;
    }

    num_passwords--;
}

void list_passwords() {
    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - Last updated: %s\n", passwords[i].name, ctime(&passwords[i].last_updated));
    }
}

int main() {
    add_password("example.com", "password123");
    add_password("google.com", "secret456");

    list_passwords();

    update_password("example.com", "new_password789");
    list_passwords();

    delete_password("google.com");
    list_passwords();

    return 0;
}