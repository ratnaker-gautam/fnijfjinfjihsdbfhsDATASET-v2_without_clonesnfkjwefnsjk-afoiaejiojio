//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: safe
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *name;
    char *password;
    int attempts;
};

void init_passwords(struct password *passwords) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = malloc(20 * sizeof(char));
        passwords[i].password = malloc(20 * sizeof(char));
        passwords[i].attempts = 0;
    }
}

void add_password(struct password *passwords, char *name, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, name) != 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached\n");
        return;
    }
    passwords[i].name = name;
    passwords[i].password = password;
    passwords[i].attempts = 0;
}

void check_password(struct password *passwords, char *name, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].name, name) == 0) {
            if (strcmp(passwords[i].password, password) == 0) {
                passwords[i].attempts++;
                if (passwords[i].attempts > MAX_ATTEMPTS) {
                    passwords[i].attempts = 0;
                }
                return;
            }
        }
    }
    printf("Error: Invalid password\n");
}

void print_passwords(struct password *passwords) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("%d. %s (%d attempt(s))\n", i + 1, passwords[i].name, passwords[i].attempts);
    }
}

int main() {
    struct password passwords[MAX_PASSWORDS];
    char name[20];
    char password[20];
    int attempts = 0;

    init_passwords(passwords);

    while (1) {
        printf("Enter name or password: ");
        fgets(name, 20, stdin);
        printf("Enter password: ");
        fgets(password, 20, stdin);

        check_password(passwords, name, password);

        if (attempts == MAX_ATTEMPTS) {
            printf("Error: Maximum number of attempts reached\n");
            break;
        }

        attempts++;
    }

    print_passwords(passwords);

    return 0;
}