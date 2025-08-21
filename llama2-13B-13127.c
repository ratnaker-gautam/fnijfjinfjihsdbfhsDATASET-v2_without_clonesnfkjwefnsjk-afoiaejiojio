//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>

#define MAX_NAME_LEN 20
#define MAX_PASS_LEN 20

// Structure to store user account information
struct user_info {
    char name[MAX_NAME_LEN];
    char pass[MAX_PASS_LEN];
};

// Function to create a new user account
void create_user(struct user_info *user) {
    // Create a new user entry in the passwd file
    FILE *passwd = fopen("/etc/passwd", "a");
    if (passwd == NULL) {
        perror("Error opening passwd file");
        return;
    }

    // Write the user entry to the passwd file
    fprintf(passwd, "%s:%s:%d:%d:%d\n", user->name, user->pass, 0, 0, 0);

    // Close the passwd file
    fclose(passwd);
}

// Function to delete a user account
void delete_user(char *name) {
    // Open the passwd file in read-only mode
    FILE *passwd = fopen("/etc/passwd", "r");
    if (passwd == NULL) {
        perror("Error opening passwd file");
        return;
    }

    // Search for the user entry in the passwd file
    char line[1024];
    while (fgets(line, 1024, passwd) != NULL) {
        if (strcmp(line, name) == 0) {
            // Found the user entry, delete it
            unlink(line);
            break;
        }
    }

    // Close the passwd file
    fclose(passwd);
}

// Function to change a user's password
void change_pass(char *old_pass, char *new_pass, char *name) {
    // Open the passwd file in read-write mode
    FILE *passwd = fopen("/etc/passwd", "r+");
    if (passwd == NULL) {
        perror("Error opening passwd file");
        return;
    }

    // Search for the user entry in the passwd file
    char line[1024];
    while (fgets(line, 1024, passwd) != NULL) {
        if (strcmp(line, name) == 0) {
            // Found the user entry, update the password
            strcpy(line, new_pass);
            break;
        }
    }

    // Close the passwd file
    fclose(passwd);
}

int main() {
    // Prompt the user for the name and password of the user to create/delete/change
    printf("Enter the name of the user: ");
    char name[MAX_NAME_LEN];
    fgets(name, MAX_NAME_LEN, stdin);

    printf("Enter the password of the user: ");
    char pass[MAX_PASS_LEN];
    fgets(pass, MAX_PASS_LEN, stdin);

    // Create a new user account
    struct user_info user = { .name = name, .pass = pass };
    create_user(&user);

    // Delete a user account
    char *delete_name = "root";
    delete_user(delete_name);

    // Change a user's password
    char *old_pass = "password123";
    char *new_pass = "newpassword456";
    change_pass(old_pass, new_pass, name);

    return 0;
}