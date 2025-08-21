//Gemma-7B DATASET v1.0 Category: Password management ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PASSWORDS 10

struct Password {
    char *name;
    char *password;
    int flag;
};

int main() {
    struct Password passwords[MAX_PASSWORDS];

    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        passwords[i].flag = 0;
    }

    int password_count = 0;
    char command[256];

    while (1) {
        printf("Enter command (add, list, exit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            add_password(passwords, &password_count);
        } else if (strcmp(command, "list") == 0) {
            list_passwords(passwords, password_count);
        } else if (strcmp(command, "exit") == 0) {
            exit(0);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}

void add_password(struct Password *passwords, int *password_count) {
    printf("Enter password name: ");
    char *name = malloc(256);
    scanf("%s", name);

    printf("Enter password: ");
    char *password = malloc(256);
    scanf("%s", password);

    passwords[*password_count].name = name;
    passwords[*password_count].password = password;
    passwords[*password_count].flag = 0;

    (*password_count)++;
}

void list_passwords(struct Password *passwords, int password_count) {
    for (int i = 0; i < password_count; i++) {
        if (passwords[i].flag == 0) {
            printf("%s: %s\n", passwords[i].name, passwords[i].password);
        }
    }
}