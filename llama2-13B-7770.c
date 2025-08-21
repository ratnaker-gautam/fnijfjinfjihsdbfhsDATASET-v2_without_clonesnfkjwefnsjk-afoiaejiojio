//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: configurable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <termios.h>
#include <utime.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20
#define PASSWORD_FILE "passwords.dat"

struct password {
    char *name;
    char *password;
};

int main(void) {
    struct password passwords[MAX_PASSWORDS];
    int i, fd;

    // Initialize passwords array
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = NULL;
        passwords[i].password = NULL;
    }

    // Read password file
    fd = open(PASSWORD_FILE, O_RDONLY);
    if (fd == -1) {
        perror("Error opening password file");
        return 1;
    }
    char buffer[1024];
    while (read(fd, buffer, 1023) > 0) {
        char *token = strtok(buffer, ":");
        char *name = strtok(NULL, ":");
        char *password = strtok(NULL, "\0");
        if (name && password) {
            passwords[i].name = name;
            passwords[i].password = password;
            i++;
        }
    }
    close(fd);

    // Print list of passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (passwords[i].name) {
            printf("Password for %s: %s\n", passwords[i].name, passwords[i].password);
        }
    }

    // Add new password
    char *new_password = getpass("Enter new password: ");
    if (new_password) {
        for (i = 0; i < MAX_PASSWORDS; i++) {
            if (!passwords[i].name) {
                break;
            }
        }
        if (i == MAX_PASSWORDS) {
            printf("Error: Maximum number of passwords reached\n");
            free(new_password);
            return 1;
        }
        passwords[i].name = strdup(getpass("Enter username: "));
        passwords[i].password = new_password;
        write(fd, passwords[i].name, strlen(passwords[i].name));
        write(fd, ":", 1);
        write(fd, passwords[i].password, strlen(passwords[i].password));
        write(fd, "\0", 1);
        printf("New password added\n");
    }

    // Edit existing password
    char *edit_password = getpass("Enter password to edit: ");
    if (edit_password) {
        for (i = 0; i < MAX_PASSWORDS; i++) {
            if (passwords[i].name && strcmp(passwords[i].password, edit_password) == 0) {
                break;
            }
        }
        if (i == MAX_PASSWORDS) {
            printf("Error: Password not found\n");
            free(edit_password);
            return 1;
        }
        char *new_password = getpass("Enter new password: ");
        if (new_password) {
            passwords[i].password = new_password;
            write(fd, passwords[i].name, strlen(passwords[i].name));
            write(fd, ":", 1);
            write(fd, passwords[i].password, strlen(passwords[i].password));
            write(fd, "\0", 1);
            printf("Password updated\n");
        }
        free(edit_password);
    }

    // Remove password
    char *remove_password = getpass("Enter password to remove: ");
    if (remove_password) {
        for (i = 0; i < MAX_PASSWORDS; i++) {
            if (passwords[i].name && strcmp(passwords[i].password, remove_password) == 0) {
                break;
            }
        }
        if (i == MAX_PASSWORDS) {
            printf("Error: Password not found\n");
            free(remove_password);
            return 1;
        }
        unlink(PASSWORD_FILE);
        passwords[i].name = NULL;
        passwords[i].password = NULL;
        i--;
        printf("Password removed\n");
    }

    return 0;
}