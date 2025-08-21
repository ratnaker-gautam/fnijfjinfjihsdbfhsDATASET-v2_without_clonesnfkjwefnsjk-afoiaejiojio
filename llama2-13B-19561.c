//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: standalone
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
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
        passwords[i].name = malloc(10 * sizeof(char));
        passwords[i].password = malloc(10 * sizeof(char));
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
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    passwords[i].name = name;
    passwords[i].password = password;
    passwords[i].attempts = 0;
}

void check_password(struct password *passwords, char *password) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            break;
        }
    }

    if (i == MAX_PASSWORDS) {
        printf("Error: Invalid password.\n");
        return;
    }

    passwords[i].attempts++;

    if (passwords[i].attempts > MAX_ATTEMPTS) {
        printf("Error: Too many attempts. Password locked.\n");
        return;
    }
}

void display_passwords(struct password *passwords) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("%d. %s (%d attempts)\n", i + 1, passwords[i].name, passwords[i].attempts);
    }
}

int main() {
    struct password passwords[MAX_PASSWORDS];
    char *password;

    init_passwords(passwords);

    do {
        printf("Enter a password or 'q' to quit: ");
        scanf(" %c", &password);

        if (password[0] == 'q') {
            break;
        }

        add_password(passwords, "John", password);
        check_password(passwords, password);
    } while (1);

    display_passwords(passwords);

    return 0;
}