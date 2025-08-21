//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

// Structure to store password information
struct password {
    char *username;
    char *password;
    int attempts;
};

// Function to read password from user
void read_password(struct password *password) {
    printf("Enter username: ");
    fgets(password->username, 50, stdin);
    printf("Enter password: ");
    fgets(password->password, 50, stdin);
}

// Function to check if password is correct
int check_password(struct password *password, char *correct_password) {
    int ret = 0;
    if (strcmp(password->password, correct_password) == 0) {
        ret = 1;
    }
    return ret;
}

// Function to attempt to login
int attempt_login(struct password *password) {
    int ret = 0;
    if (check_password(password, password->password)) {
        ret = 1;
    } else {
        password->attempts++;
        if (password->attempts < MAX_ATTEMPTS) {
            ret = attempt_login(password);
        }
    }
    return ret;
}

// Function to main function
int main() {
    struct password passwords[MAX_PASSWORDS];
    int i;

    // Initialize passwords array
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username = NULL;
        passwords[i].password = NULL;
        passwords[i].attempts = 0;
    }

    // Read passwords from file
    char line[100];
    FILE *file = fopen("passwords.txt", "r");
    if (file == NULL) {
        perror("Error opening passwords file");
        return 1;
    }
    while (fgets(line, 100, file) != NULL) {
        char *token;
        token = strtok(line, ":");
        passwords[i].username = token;
        token = strtok(NULL, ":");
        passwords[i].password = token;
        passwords[i].attempts = 0;
        i++;
    }
    fclose(file);

    // Loop through passwords and attempt to login
    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (attempt_login(&passwords[i])) {
            printf("Login successful for %s\n", passwords[i].username);
        } else {
            printf("Login failed for %s\n", passwords[i].username);
        }
    }

    return 0;
}