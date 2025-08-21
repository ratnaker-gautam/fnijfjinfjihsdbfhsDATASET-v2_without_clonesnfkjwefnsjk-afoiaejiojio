//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PASSWORDS 5
#define MAX_LENGTH 20

// Structure to store password information
struct password {
    char *name;
    char *password[MAX_LENGTH];
};

// Function to read password from user
void read_password(struct password *passwords) {
    int i, len;
    char line[100];

    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("Enter password for %s: ", passwords[i].name);
        fgets(line, 100, stdin);
        len = strlen(line);
        passwords[i].password[len - 1] = '\0';
    }
}

// Function to check if password is correct
int check_password(struct password *passwords, char *password) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        if (strcmp(passwords[i].password, password) == 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    struct password passwords[MAX_PASSWORDS];
    char password[MAX_LENGTH];

    // Read passwords from user
    read_password(passwords);

    // Check if password is correct
    if (check_password(passwords, "hello")) {
        printf("Correct password! \n");
    } else {
        printf("Incorrect password. \n");
    }

    return 0;
}