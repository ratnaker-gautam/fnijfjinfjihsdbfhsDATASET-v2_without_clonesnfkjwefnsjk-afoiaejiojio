//Falcon-180B DATASET v1.0 Category: Password management ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 16

typedef struct {
    char username[32];
    char password[PASSWORD_LENGTH];
    time_t last_updated;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Too many passwords!\n");
        return;
    }
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);
    passwords[num_passwords].last_updated = time(NULL);
    num_passwords++;
}

void update_password(int index, char* password) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index!\n");
        return;
    }
    strcpy(passwords[index].password, password);
    passwords[index].last_updated = time(NULL);
}

void delete_password(int index) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index!\n");
        return;
    }
    memset(&passwords[index], 0, sizeof(Password));
    num_passwords--;
}

void list_passwords() {
    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s (Last updated: %s)\n", passwords[i].username, passwords[i].password, ctime(&passwords[i].last_updated));
    }
}

int main() {
    add_password("example@gmail.com", "password123");
    add_password("test@gmail.com", "testpassword");
    list_passwords();
    update_password(0, "newpassword");
    list_passwords();
    delete_password(1);
    list_passwords();
    return 0;
}