//Falcon-180B DATASET v1.0 Category: Password management ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char *username;
    char *password;
    int is_favorite;
} PasswordEntry;

PasswordEntry passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *username, char *password, int is_favorite) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    PasswordEntry *entry = &passwords[num_passwords];
    entry->username = strdup(username);
    entry->password = strdup(password);
    entry->is_favorite = is_favorite;

    num_passwords++;
}

void print_passwords() {
    printf("Username\tPassword\tIs Favorite\n");
    for (int i = 0; i < num_passwords; i++) {
        PasswordEntry *entry = &passwords[i];
        printf("%s\t%s\t%d\n", entry->username, entry->password, entry->is_favorite);
    }
}

void search_passwords(char *query) {
    for (int i = 0; i < num_passwords; i++) {
        PasswordEntry *entry = &passwords[i];
        if (strstr(entry->username, query) || strstr(entry->password, query)) {
            printf("Username: %s\nPassword: %s\nIs Favorite: %d\n", entry->username, entry->password, entry->is_favorite);
        }
    }
}

int main() {
    add_password("example@gmail.com", "password123", 1);
    add_password("test@gmail.com", "testpassword", 0);

    print_passwords();

    search_passwords("gmail");

    return 0;
}