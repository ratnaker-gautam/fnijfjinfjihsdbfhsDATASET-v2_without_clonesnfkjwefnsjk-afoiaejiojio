//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESOURCES 100
#define RESOURCE_NAME_LENGTH 30

typedef struct {
    char name[RESOURCE_NAME_LENGTH];
    int quantity;
    char location[RESOURCE_NAME_LENGTH];
    int last_found; // Time or any other way to signify last found
} Resource;

typedef struct {
    Resource resources[MAX_RESOURCES];
    int count;
} ResourceDB;

void initializeDB(ResourceDB *db) {
    db->count = 0;
}

void addResource(ResourceDB *db, char *name, int quantity, char *location) {
    if (db->count >= MAX_RESOURCES) {
        printf("Database full, can't add more resources.\n");
        return;
    }
    strcpy(db->resources[db->count].name, name);
    db->resources[db->count].quantity = quantity;
    strcpy(db->resources[db->count].location, location);
    db->resources[db->count].last_found = rand() % 100; // Random time for simplicity
    db->count++;
}

void searchResource(ResourceDB *db, char *name) {
    for (int i = 0; i < db->count; i++) {
        if (strcmp(db->resources[i].name, name) == 0) {
            printf("Resource Found: %s\n", db->resources[i].name);
            printf("Quantity: %d, Location: %s, Last Found: %d\n",
                   db->resources[i].quantity,
                   db->resources[i].location,
                   db->resources[i].last_found);
            return;
        }
    }
    printf("Resource %s not found in the database.\n", name);
}

void displayAllResources(ResourceDB *db) {
    printf("Listing all resources:\n");
    for (int i = 0; i < db->count; i++) {
        printf("%d. %s - Quantity: %d, Location: %s, Last Found: %d\n",
               i + 1,
               db->resources[i].name,
               db->resources[i].quantity,
               db->resources[i].location,
               db->resources[i].last_found);
    }
}

int main() {
    ResourceDB db;
    initializeDB(&db);

    addResource(&db, "Water", 500, "Old Warehouse");
    addResource(&db, "Food", 300, "Survival Camp");
    addResource(&db, "Medicine", 100, "Abandoned Hospital");
    addResource(&db, "Fuel", 200, "Gas Station");
    addResource(&db, "Weapons", 50, "Military Outpost");

    char command[50];
    char resourceName[RESOURCE_NAME_LENGTH];

    while (1) {
        printf("\nEnter command (search, list, exit): ");
        scanf("%s", command);

        if (strcmp(command, "search") == 0) {
            printf("Enter the name of the resource to search: ");
            scanf("%s", resourceName);
            searchResource(&db, resourceName);
        } else if (strcmp(command, "list") == 0) {
            displayAllResources(&db);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the resource database program.\n");
            break;
        } else {
            printf("Unknown command. Please use 'search', 'list', or 'exit'.\n");
        }
    }

    return 0;
}