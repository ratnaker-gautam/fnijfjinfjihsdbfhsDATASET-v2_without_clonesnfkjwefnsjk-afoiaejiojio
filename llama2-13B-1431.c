//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <termios.h>

#define MAX_PASSWORDS 100
#define MAX_ATTEMPTS 3

struct password_entry {
    char *username;
    char *password;
    int attempts;
};

struct password_db {
    int num_entries;
    struct password_entry entries[MAX_PASSWORDS];
};

void init_password_db(struct password_db *db) {
    memset(db, 0, sizeof(struct password_db));
}

void add_password(struct password_db *db, char *username, char *password) {
    int i = db->num_entries;
    db->entries[i].username = username;
    db->entries[i].password = password;
    db->entries[i].attempts = 0;
    db->num_entries++;
}

int check_password(struct password_db *db, char *username, char *password) {
    int i = 0;
    for (; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].username, username) == 0) {
            if (strcmp(db->entries[i].password, password) == 0) {
                return 1;
            } else {
                break;
            }
        }
    }
    return 0;
}

void login(struct password_db *db, char *username, char *password) {
    int i = 0;
    for (; i < db->num_entries; i++) {
        if (strcmp(db->entries[i].username, username) == 0) {
            if (db->entries[i].attempts < MAX_ATTEMPTS) {
                if (strcmp(db->entries[i].password, password) == 0) {
                    db->entries[i].attempts = 0;
                    printf("Login successful\n");
                    return;
                } else {
                    db->entries[i].attempts++;
                    printf("Incorrect password, attempt %d of %d\n", db->entries[i].attempts, MAX_ATTEMPTS);
                }
            } else {
                printf("Too many incorrect attempts, account locked\n");
            }
        }
    }
    printf("Invalid username or password\n");
}

int main() {
    struct password_db db;
    init_password_db(&db);

    char *usernames[] = {"user1", "user2", "user3"};
    char *passwords[] = {"password1", "password2", "password3"};
    int i;

    for (i = 0; i < sizeof(usernames) / sizeof(char *); i++) {
        add_password(&db, usernames[i], passwords[i]);
    }

    while (1) {
        char *username = malloc(100);
        char *password = malloc(100);
        printf("Enter username: ");
        fgets(username, 100, stdin);
        printf("Enter password: ");
        fgets(password, 100, stdin);

        login(&db, username, password);
    }

    return 0;
}