//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 50

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} User;

typedef struct {
    User users[MAX_RECORDS];
    int count;
} UserDatabase;

void initDatabase(UserDatabase *db) {
    db->count = 0;
}

void addUser(UserDatabase *db, const char *name, const char *email) {
    if (db->count < MAX_RECORDS) {
        db->users[db->count].id = db->count + 1;
        strncpy(db->users[db->count].name, name, NAME_LENGTH - 1);
        strncpy(db->users[db->count].email, email, EMAIL_LENGTH - 1);
        db->users[db->count].name[NAME_LENGTH - 1] = '\0';  // Ensure null termination
        db->users[db->count].email[EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
        db->count++;
        printf("User added: %s <%s>\n", name, email);
    } else {
        printf("Database is full! Unable to add user.\n");
    }
}

void displayUsers(const UserDatabase *db) {
    printf("Current Users in Database:\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s, Email: %s\n", 
               db->users[i].id, 
               db->users[i].name, 
               db->users[i].email);
    }
}

User* findUserById(const UserDatabase *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i].id == id) {
            return &db->users[i];
        }
    }
    return NULL;
}

void updateUserEmail(UserDatabase *db, int id, const char *newEmail) {
    User *user = findUserById(db, id);
    if (user) {
        strncpy(user->email, newEmail, EMAIL_LENGTH - 1);
        user->email[EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
        printf("Email updated for user ID %d to %s\n", id, newEmail);
    } else {
        printf("User with ID %d not found!\n", id);
    }
}

void deleteUser(UserDatabase *db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i].id == id) {
            // Shift users down to fill gap
            for (int j = i; j < db->count - 1; j++) {
                db->users[j] = db->users[j + 1];
            }
            db->count--;
            printf("User with ID %d has been deleted.\n", id);
            return;
        }
    }
    printf("User with ID %d not found!\n", id);
}

int main() {
    UserDatabase db;
    initDatabase(&db);

    addUser(&db, "Alice Smith", "alice@example.com");
    addUser(&db, "Bob Johnson", "bob@example.com");
    displayUsers(&db);

    updateUserEmail(&db, 1, "alice.new-email@example.com");
    displayUsers(&db);

    deleteUser(&db, 2);
    displayUsers(&db);

    // Test deleting a non-existent user
    deleteUser(&db, 5);

    // Adding more users
    addUser(&db, "Charlie Brown", "charlie@example.com");
    addUser(&db, "David Wilson", "david@example.com");
    displayUsers(&db);

    return 0;
}