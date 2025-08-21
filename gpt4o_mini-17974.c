//GPT-4o-mini DATASET v1.0 Category: Database simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_LENGTH 50
#define DESC_LENGTH 150

typedef struct {
    int id;
    char name[NAME_LENGTH];
    char description[DESC_LENGTH];
} Survivor;

typedef struct {
    Survivor records[MAX_RECORDS];
    int count;
} SurvivorDatabase;

// Function prototypes
void initializeDatabase(SurvivorDatabase *db);
void addSurvivor(SurvivorDatabase *db, const char *name, const char *description);
void displaySurvivors(const SurvivorDatabase *db);
void deleteSurvivor(SurvivorDatabase *db, int id);
void saveDatabase(const SurvivorDatabase *db);
void loadDatabase(SurvivorDatabase *db);

int main() {
    SurvivorDatabase db;
    initializeDatabase(&db);
    loadDatabase(&db);
    
    while (1) {
        printf("\n--- Survivor Database ---\n");
        printf("1. Add Survivor\n");
        printf("2. Display Survivors\n");
        printf("3. Delete Survivor\n");
        printf("4. Save Changes\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        
        int choice;
        scanf("%d", &choice);
        getchar(); // Consume newline
        
        if (choice == 1) {
            char name[NAME_LENGTH];
            char description[DESC_LENGTH];
            
            printf("Enter survivor's name: ");
            fgets(name, NAME_LENGTH, stdin);
            name[strcspn(name, "\n")] = 0; // Remove trailing newline
            
            printf("Enter survivor's description: ");
            fgets(description, DESC_LENGTH, stdin);
            description[strcspn(description, "\n")] = 0; // Remove trailing newline
            
            addSurvivor(&db, name, description);
            printf("Survivor added!\n");
        } else if (choice == 2) {
            displaySurvivors(&db);
        } else if (choice == 3) {
            int id;
            printf("Enter survivor ID to delete: ");
            scanf("%d", &id);
            deleteSurvivor(&db, id);
        } else if (choice == 4) {
            saveDatabase(&db);
            printf("Database saved.\n");
        } else if (choice == 5) {
            saveDatabase(&db); // Save before exiting
            break;
        } else {
            printf("Invalid option. Try again.\n");
        }
    }
    
    return 0;
}

void initializeDatabase(SurvivorDatabase *db) {
    db->count = 0;
}

void addSurvivor(SurvivorDatabase *db, const char *name, const char *description) {
    if (db->count < MAX_RECORDS) {
        db->records[db->count].id = db->count + 1; // IDs start from 1
        strncpy(db->records[db->count].name, name, NAME_LENGTH);
        strncpy(db->records[db->count].description, description, DESC_LENGTH);
        db->count++;
    } else {
        printf("Database is full! Cannot add more survivors.\n");
    }
}

void displaySurvivors(const SurvivorDatabase *db) {
    if (db->count == 0) {
        printf("No survivors found!\n");
        return;
    }
    printf("\n--- List of Survivors ---\n");
    for (int i = 0; i < db->count; i++) {
        printf("ID: %d, Name: %s, Description: %s\n", db->records[i].id, db->records[i].name, db->records[i].description);
    }
}

void deleteSurvivor(SurvivorDatabase *db, int id) {
    if (id < 1 || id > db->count) {
        printf("No survivor with that ID exists.\n");
        return;
    }
    for (int i = id - 1; i < db->count - 1; i++) {
        db->records[i] = db->records[i + 1];
    }
    db->count--;
    printf("Survivor removed!\n");
}

void saveDatabase(const SurvivorDatabase *db) {
    FILE *file = fopen("survivors.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < db->count; i++) {
        fprintf(file, "%d;%s;%s\n", db->records[i].id, db->records[i].name, db->records[i].description);
    }
    fclose(file);
}

void loadDatabase(SurvivorDatabase *db) {
    FILE *file = fopen("survivors.txt", "r");
    if (!file) {
        printf("No previous data found. Starting fresh.\n");
        return;
    }

    while (fscanf(file, "%d;%49[^;];%149[^\n]\n", &db->records[db->count].id, db->records[db->count].name, db->records[db->count].description) == 3) {
        db->count++;
    }
    fclose(file);
}