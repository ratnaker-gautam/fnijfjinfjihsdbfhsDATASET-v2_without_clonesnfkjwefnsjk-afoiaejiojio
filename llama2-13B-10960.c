//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *username;
    char *password;
};

struct password *passwords[MAX_PASSWORDS];
int attempts[MAX_ATTEMPTS];

void init_passwords() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i] = malloc(sizeof(struct password));
        passwords[i]->username = malloc(20);
        passwords[i]->password = malloc(20);
    }
}

void add_password(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i]->username, username) != 0) {
            break;
        }
    }
    if (i == MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached\n");
        return;
    }
    passwords[i]->username = username;
    passwords[i]->password = password;
}

void login(char *username, char *password) {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i]->username, username) == 0) {
            if (strcmp(passwords[i]->password, password) == 0) {
                printf("Logged in successfully as %s\n", username);
                return;
            } else {
                attempts[i]++;
                if (attempts[i] >= MAX_ATTEMPTS) {
                    printf("Error: Maximum number of attempts reached for %s\n", username);
                    return;
                }
            }
        }
    }
    printf("Invalid username or password\n");
}

void logout() {
    int i;
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i]->username != NULL) {
            free(passwords[i]->username);
            passwords[i]->username = NULL;
        }
        if (passwords[i]->password != NULL) {
            free(passwords[i]->password);
            passwords[i]->password = NULL;
        }
    }
}

int main() {
    init_passwords();
    char *username;
    char *password;
    do {
        printf("Username: ");
        scanf("%19s", username);
        printf("Password: ");
        scanf("%19s", password);
        login(username, password);
    } while (1);
    logout();
    return 0;
}