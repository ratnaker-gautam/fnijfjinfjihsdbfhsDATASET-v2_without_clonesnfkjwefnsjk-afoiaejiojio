//Gemma-7B DATASET v1.0 Category: Password management ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 10
#define MAX_PASSWORD_LENGTH 255

typedef struct Password {
    char *name;
    char *password;
} Password;

int main() {
    Password passwords[MAX_PASSWORDS];
    int num_passwords = 0;

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
    }

    while (1) {
        char command[20];

        printf("Enter command (add, list, exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            add_password(passwords, &num_passwords);
        } else if (strcmp(command, "list") == 0) {
            list_passwords(passwords, num_passwords);
        } else if (strcmp(command, "exit") == 0) {
            exit(0);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}

void add_password(Password *passwords, int *num_passwords) {
    if (*num_passwords >= MAX_PASSWORDS) {
        printf("Error: maximum number of passwords reached.\n");
        return;
    }

    passwords[*num_passwords].name = malloc(MAX_PASSWORD_LENGTH);
    passwords[*num_passwords].password = malloc(MAX_PASSWORD_LENGTH);

    printf("Enter password name: ");
    scanf("%s", passwords[*num_passwords].name);

    printf("Enter password: ");
    scanf("%s", passwords[*num_passwords].password);

    (*num_passwords)++;
}

void list_passwords(Password *passwords, int num_passwords) {
    for (int i = 0; i < num_passwords; i++) {
        if (passwords[i].name) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}