//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define EMAIL_LENGTH 100

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char email[EMAIL_LENGTH];
} User;

typedef struct {
    User users[MAX_ENTRIES];
    int count;
} UserDatabase;

void initDatabase(UserDatabase* db) {
    db->count = 0;
    printf("Database initialized! Ready to shock you with data!\n");
}

void addUser(UserDatabase* db, const char* name, const char* email) {
    if (db->count >= MAX_ENTRIES) {
        printf("Whoa! Database full! Can't add more users!\n");
        return;
    }
    int id = db->count + 1; // IDs start from 1
    User newUser;
    newUser.id = id;
    strncpy(newUser.name, name, NAME_LENGTH);
    strncpy(newUser.email, email, EMAIL_LENGTH);
    db->users[db->count++] = newUser;

    printf("User added successfully! ID: %d Name: %s Email: %s\n", id, name, email);
}

void printUsers(const UserDatabase* db) {
    if (db->count == 0) {
        printf("No users found! What a shocking surprise!\n");
    } else {
        printf("Current users in the database:\n");
        for (int i = 0; i < db->count; i++) {
            printf("ID: %d, Name: %s, Email: %s\n", db->users[i].id, db->users[i].name, db->users[i].email);
        }
    }
}

void findUserById(const UserDatabase* db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i].id == id) {
            printf("Shocking discovery! User found: ID: %d, Name: %s, Email: %s\n", db->users[i].id, db->users[i].name, db->users[i].email);
            return;
        }
    }
    printf("Surprise! User with ID %d not found!\n", id);
}

void deleteUserById(UserDatabase* db, int id) {
    for (int i = 0; i < db->count; i++) {
        if (db->users[i].id == id) {
            printf("Shock! User with ID %d deleted!\n", id);
            for (int j = i; j < db->count - 1; j++) {
                db->users[j] = db->users[j + 1];
            }
            db->count--;
            return;
        }
    }
    printf("Mind blown! User with ID %d does not exist!\n", id);
}

int main() {
    UserDatabase db;
    initDatabase(&db);

    addUser(&db, "Alice", "alice@example.com");
    addUser(&db, "Bob", "bob@example.com");
    printUsers(&db);

    findUserById(&db, 1);
    findUserById(&db, 3); // Not added, expect a shock!

    deleteUserById(&db, 2);
    printUsers(&db);
    deleteUserById(&db, 3); // Not found, more shocks!

    addUser(&db, "Charlie", "charlie@example.com");
    printUsers(&db);

    return 0;
}