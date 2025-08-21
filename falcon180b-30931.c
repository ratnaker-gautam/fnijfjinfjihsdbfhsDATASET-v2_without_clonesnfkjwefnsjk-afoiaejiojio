//Falcon-180B DATASET v1.0 Category: Password management ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    time_t last_modified;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Password limit reached\n");
        return;
    }

    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);
    passwords[num_passwords].last_modified = time(NULL);

    num_passwords++;
}

void update_password(int index, char* new_password) {
    if (index >= num_passwords || index < 0) {
        printf("Error: Invalid password index\n");
        return;
    }

    strcpy(passwords[index].password, new_password);
    passwords[index].last_modified = time(NULL);
}

void delete_password(int index) {
    if (index >= num_passwords || index < 0) {
        printf("Error: Invalid password index\n");
        return;
    }

    num_passwords--;

    for (int i = index; i < num_passwords; i++) {
        strcpy(passwords[i].username, passwords[i+1].username);
        strcpy(passwords[i].password, passwords[i+1].password);
        passwords[i].last_modified = passwords[i+1].last_modified;
    }
}

void list_passwords() {
    printf("Passwords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s (Last modified: %s)\n", passwords[i].username, passwords[i].password, ctime(&passwords[i].last_modified));
    }
}

int main() {
    add_password("example@example.com", "password123");
    update_password(0, "new_password456");
    list_passwords();
    delete_password(0);
    list_passwords();

    return 0;
}