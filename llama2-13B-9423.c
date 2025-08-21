//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define PASSWORD_FILE "passwords.dat"
#define MAX_PASSWORDS 100

// Structure to store password information
struct password {
    char *username;
    char *password;
};

// Function to read passwords from file
struct password *read_passwords(void) {
    struct password *passwords = NULL;
    int fd = open(PASSWORD_FILE, O_RDONLY);
    if (fd == -1) {
        perror("Error opening password file");
        return NULL;
    }

    // Read password file into memory
    char buffer[1024];
    size_t len = read(fd, buffer, sizeof(buffer));
    if (len == -1) {
        perror("Error reading password file");
        close(fd);
        return NULL;
    }

    // Tokenize the password string
    char *token = strtok(buffer, "\n");
    int i = 0;
    passwords = (struct password *)calloc(1, sizeof(struct password));
    while (token != NULL) {
        passwords[i].username = token;
        token = strtok(NULL, ":");
        passwords[i].password = token;
        i++;
    }

    close(fd);
    return passwords;
}

// Function to add a new password to the file
void add_password(struct password *passwords, int count, char *username, char *password) {
    // Check if the username already exists in the list
    for (int i = 0; i < count; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            // Username already exists, update the password
            passwords[i].password = password;
            return;
        }
    }

    // Username does not exist, add a new entry
    passwords = (struct password *)realloc(passwords, (count + 1) * sizeof(struct password));
    passwords[count].username = username;
    passwords[count].password = password;
    count++;
}

// Function to retrieve a password from the file
char *get_password(struct password *passwords, char *username) {
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return passwords[i].password;
        }
    }
    return NULL;
}

int main(void) {
    struct password *passwords = read_passwords();
    if (passwords == NULL) {
        return 1;
    }

    char *username = "johndoe";
    char *password = "password123";
    add_password(passwords, MAX_PASSWORDS, username, password);

    // Retrieve the password for the given username
    char *ret = get_password(passwords, username);
    if (ret == NULL) {
        printf("Password not found\n");
    } else {
        printf("Password found: %s\n", ret);
    }

    free(passwords);
    return 0;
}