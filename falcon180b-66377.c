//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

struct password {
    char *username;
    char *password;
};

int main() {
    struct password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    while (num_passwords < MAX_PASSWORDS) {
        printf("Enter a username: ");
        char username[MAX_PASSWORD_LENGTH];
        fgets(username, MAX_PASSWORD_LENGTH, stdin);
        username[strcspn(username, "\n")] = '\0';

        printf("Enter a password: ");
        char password[MAX_PASSWORD_LENGTH];
        fgets(password, MAX_PASSWORD_LENGTH, stdin);
        password[strcspn(password, "\n")] = '\0';

        passwords[num_passwords].username = strdup(username);
        passwords[num_passwords].password = strdup(password);

        num_passwords++;
    }

    printf("Enter a username to search for: ");
    char search_username[MAX_PASSWORD_LENGTH];
    fgets(search_username, MAX_PASSWORD_LENGTH, stdin);
    search_username[strcspn(search_username, "\n")] = '\0';

    int found = 0;
    for (int i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, search_username) == 0) {
            printf("Password for %s: %s\n", search_username, passwords[i].password);
            found = 1;
        }
    }

    if (!found) {
        printf("Username not found.\n");
    }

    return 0;
}