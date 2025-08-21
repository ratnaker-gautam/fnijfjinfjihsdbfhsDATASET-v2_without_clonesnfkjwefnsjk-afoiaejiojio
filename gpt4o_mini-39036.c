//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 30
#define MAX_DATA_SIZE 256

typedef struct {
    char name[MAX_NAME_LENGTH];
    char *data; // Dynamically allocated data for cybernetic information
    int id;
} User;

typedef struct {
    User *users[MAX_USERS];
    int count;
} Database;

void initialize_database(Database *db) {
    db->count = 0;
    for (int i = 0; i < MAX_USERS; i++) {
        db->users[i] = NULL;
    }
}

User *create_user(const char *name, const char *data, int id) {
    User *new_user = (User *)malloc(sizeof(User));
    if (!new_user) {
        perror("Failed to allocate user");
        exit(EXIT_FAILURE);
    }

    strncpy(new_user->name, name, MAX_NAME_LENGTH);
    new_user->data = (char *)malloc(MAX_DATA_SIZE);
    if (!new_user->data) {
        perror("Failed to allocate user data");
        free(new_user); // Free user if data allocation fails
        exit(EXIT_FAILURE);
    }
    strncpy(new_user->data, data, MAX_DATA_SIZE);
    new_user->id = id;

    return new_user;
}

void add_user(Database *db, const char *name, const char *data) {
    if (db->count >= MAX_USERS) {
        printf("Database is full, cannot add more users.\n");
        return;
    }
    
    int id = db->count + 1;  // Simple ID assignment
    db->users[db->count] = create_user(name, data, id);
    db->count++;
}

void remove_user(Database *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i] && db->users[i]->id == id) {
            free(db->users[i]->data);  // Freeing dynamically allocated data
            free(db->users[i]);         // Freeing the user structure
            db->users[i] = NULL;        // Set pointer to NULL after free

            // Shift remaining users
            for (int j = i; j < db->count - 1; j++) {
                db->users[j] = db->users[j + 1];
            }
            db->users[db->count - 1] = NULL;
            db->count--;
            printf("User ID %d removed from database.\n", id);
            return;
        }
    }
    printf("User ID %d not found in the database.\n", id);
}

void display_users(const Database *db) {
    printf("------ User Database ------\n");
    for (int i = 0; i < db->count; i++) {
        if (db->users[i]) {
            printf("ID: %d, Name: %s, Data: %s\n", 
                   db->users[i]->id, 
                   db->users[i]->name, 
                   db->users[i]->data);
        }
    }
    printf("--------------------------\n");
}

void cleanup_database(Database *db) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i]) {
            free(db->users[i]->data);
            free(db->users[i]);
            db->users[i] = NULL;
        }
    }
    db->count = 0;
}

int main() {
    Database cyber_db;
    initialize_database(&cyber_db);

    // Adding users to the database
    add_user(&cyber_db, "Neon Samurai", "Enhanced reflexes, neural implant.");
    add_user(&cyber_db, "Ghost in the Shell", "AI integrated, cyber body.");
    add_user(&cyber_db, "Cyber Witch", "Reality hacking skills, matrix manipulator.");

    // Display current users
    display_users(&cyber_db);

    // Remove a user
    remove_user(&cyber_db, 2);

    // Display users again
    display_users(&cyber_db);

    // Cleanup
    cleanup_database(&cyber_db);
    return 0;
}