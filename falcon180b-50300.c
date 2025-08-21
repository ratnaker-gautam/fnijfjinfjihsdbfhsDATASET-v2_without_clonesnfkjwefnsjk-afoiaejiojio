//Falcon-180B DATASET v1.0 Category: Password management ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100

typedef struct {
    char *username;
    char *password;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    Password *p = &passwords[num_passwords];
    p->username = strdup(username);
    p->password = strdup(password);

    num_passwords++;
}

int find_password(char *username) {
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }

    return -1;
}

void delete_password(int index) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index.\n");
        return;
    }

    free(passwords[index].username);
    free(passwords[index].password);

    for (int i = index; i < num_passwords - 1; i++) {
        Password *src = &passwords[i + 1];
        Password *dest = &passwords[i];

        *dest = *src;
    }

    num_passwords--;
}

int main() {
    char username[64];
    char password[64];

    while (1) {
        printf("Enter username: ");
        scanf("%63s", username);

        printf("Enter password: ");
        scanf("%63s", password);

        add_password(username, password);
    }

    return 0;
}