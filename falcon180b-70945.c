//Falcon-180B DATASET v1.0 Category: Password management ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <pwd.h>
#include <shadow.h>
#include <unistd.h>

#define MAX_PASSWORD_LENGTH 1024
#define PASSWORD_FILE "/etc/shadow"
#define USER_FILE "/etc/passwd"

typedef struct {
    char username[32];
    char password[MAX_PASSWORD_LENGTH];
} user_t;

void read_users(user_t *users) {
    FILE *file = fopen(USER_FILE, "r");
    if (file == NULL) {
        printf("Error reading %s\n", USER_FILE);
        exit(1);
    }

    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *username = strtok(line, ":");
        if (username == NULL) {
            continue;
        }

        user_t user;
        strncpy(user.username, username, sizeof(user.username));
        user.username[sizeof(user.username) - 1] = '\0';

        users[atoi(username) - 1] = user;
    }

    fclose(file);
}

int main(int argc, char **argv) {
    if (argc!= 4) {
        printf("Usage: %s <username> <password>\n", argv[0]);
        return 1;
    }

    user_t users[100];
    read_users(users);

    int user_id = atoi(argv[1]);
    if (user_id < 0 || user_id >= 100) {
        printf("Invalid user ID\n");
        return 1;
    }

    users[user_id - 1].password[0] = '\0';
    strncat(users[user_id - 1].password, argv[2], MAX_PASSWORD_LENGTH - 1);

    FILE *file = fopen(PASSWORD_FILE, "w");
    if (file == NULL) {
        printf("Error writing %s\n", PASSWORD_FILE);
        return 1;
    }

    for (int i = 0; i < 100; i++) {
        if (users[i].password[0]!= '\0') {
            fprintf(file, "%s:%s\n", users[i].username, users[i].password);
        }
    }

    fclose(file);

    return 0;
}