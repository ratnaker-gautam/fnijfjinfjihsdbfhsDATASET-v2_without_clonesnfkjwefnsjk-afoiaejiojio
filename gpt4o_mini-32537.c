//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 10
#define USERNAME_LENGTH 30
#define PASSWORD_LENGTH 30

typedef struct {
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];
} User;

typedef struct {
    User users[MAX_USERS];
    int userCount;
} UserDatabase;

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

UserDatabase* init_database() {
    UserDatabase *db = malloc(sizeof(UserDatabase));
    if (db == NULL) {
        handle_error("Failed to allocate memory for user database");
    }
    db->userCount = 0;
    return db;
}

void add_user(UserDatabase *db, const char *username, const char *password) {
    if (db->userCount >= MAX_USERS) {
        fprintf(stderr, "User database is full. Cannot add new user.\n");
        return;
    }
    strncpy(db->users[db->userCount].username, username, USERNAME_LENGTH);
    strncpy(db->users[db->userCount].password, password, PASSWORD_LENGTH);
    db->userCount++;
}

User* find_user(UserDatabase *db, const char *username) {
    for (int i = 0; i < db->userCount; i++) {
        if (strcmp(db->users[i].username, username) == 0) {
            return &db->users[i];
        }
    }
    return NULL;
}

void delete_user(UserDatabase *db, const char *username) {
    for (int i = 0; i < db->userCount; i++) {
        if (strcmp(db->users[i].username, username) == 0) {
            for (int j = i; j < db->userCount - 1; j++) {
                db->users[j] = db->users[j + 1];
            }
            db->userCount--;
            printf("User %s deleted successfully.\n", username);
            return;
        }
    }
    fprintf(stderr, "User %s not found. Cannot delete.\n", username);
}

void list_users(UserDatabase *db) {
    printf("Current User List:\n");
    for (int i = 0; i < db->userCount; i++) {
        printf("Username: %s\n", db->users[i].username);
    }
    if (db->userCount == 0) {
        printf("No users found in the database.\n");
    }
}

void user_management_menu(UserDatabase *db) {
    char choice;
    char username[USERNAME_LENGTH];
    char password[PASSWORD_LENGTH];

    do {
        printf("\nUser Management Menu:\n");
        printf("1. Add User\n");
        printf("2. Delete User\n");
        printf("3. List Users\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        choice = getchar();
        while (getchar() != '\n'); // clear input buffer

        switch (choice) {
            case '1':
                printf("Enter username: ");
                fgets(username, USERNAME_LENGTH, stdin);
                strtok(username, "\n"); // remove newline character
                printf("Enter password: ");
                fgets(password, PASSWORD_LENGTH, stdin);
                strtok(password, "\n"); // remove newline character
                add_user(db, username, password);
                break;
            case '2':
                printf("Enter username to delete: ");
                fgets(username, USERNAME_LENGTH, stdin);
                strtok(username, "\n"); // remove newline character
                delete_user(db, username);
                break;
            case '3':
                list_users(db);
                break;
            case '4':
                printf("Exiting user management system.\n");
                break;
            default:
                fprintf(stderr, "Invalid choice! Please select again.\n");
        }
    } while (choice != '4');
}

int main() {
    UserDatabase *db = init_database();
    user_management_menu(db);
    free(db);
    return 0;
}