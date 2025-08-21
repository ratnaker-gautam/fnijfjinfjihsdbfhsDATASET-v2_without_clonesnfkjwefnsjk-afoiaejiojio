//Falcon2-11B DATASET v1.0 Category: Password management ; Style: active
#include <stdio.h>
#include <string.h>

#define MAX_PASSWORDS 100

struct Password {
    char username[50];
    char password[100];
};

struct Password passwords[MAX_PASSWORDS];
int count = 0;

void addPassword(const char* username, const char* password) {
    if (count == MAX_PASSWORDS) {
        printf("Maximum number of passwords reached. Cannot add more passwords.\n");
        return;
    }
    strcpy(passwords[count].username, username);
    strcpy(passwords[count].password, password);
    count++;
}

void deletePassword(int index) {
    if (index >= count) {
        printf("Invalid index. Password does not exist.\n");
        return;
    }
    memset(&passwords[index], 0, sizeof(struct Password));
    count--;
}

void displayPasswords() {
    for (int i = 0; i < count; i++) {
        printf("Username: %s\n", passwords[i].username);
        printf("Password: ********\n");
    }
}

int main() {
    addPassword("john", "password123");
    addPassword("jane", "abc123");

    displayPasswords();

    deletePassword(0);

    displayPasswords();

    return 0;
}