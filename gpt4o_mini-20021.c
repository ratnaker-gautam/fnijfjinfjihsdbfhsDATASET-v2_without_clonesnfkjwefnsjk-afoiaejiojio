//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define INDEX_SIZE 256

typedef struct {
    char name[50];
    int age;
    char location[50];
} Survivor;

typedef struct {
    int recordIndex;
    char name[50];
} IndexEntry;

Survivor database[MAX_RECORDS];
IndexEntry indexTable[INDEX_SIZE];
int survivorCount = 0;
int indexCount = 0;

void addSurvivor(char *name, int age, char *location) {
    if (survivorCount < MAX_RECORDS) {
        strcpy(database[survivorCount].name, name);
        database[survivorCount].age = age;
        strcpy(database[survivorCount].location, location);

        // Create index entry
        IndexEntry newIndex;
        newIndex.recordIndex = survivorCount;
        strcpy(newIndex.name, name);
        indexTable[indexCount++] = newIndex;

        survivorCount++;
        printf("Survivor %s added to the database.\n", name);
    } else {
        printf("Database is full! Cannot add more survivors.\n");
    }
}

void sortIndex() {
    for (int i = 0; i < indexCount - 1; i++) {
        for (int j = 0; j < indexCount - i - 1; j++) {
            if (strcmp(indexTable[j].name, indexTable[j + 1].name) > 0) {
                IndexEntry temp = indexTable[j];
                indexTable[j] = indexTable[j + 1];
                indexTable[j + 1] = temp;
            }
        }
    }
}

int searchSurvivor(char *name) {
    for (int i = 0; i < indexCount; i++) {
        if (strcmp(indexTable[i].name, name) == 0) {
            return indexTable[i].recordIndex;
        }
    }
    return -1; // Not found
}

void displaySurvivor(int index) {
    if (index >= 0 && index < survivorCount) {
        printf("Name: %s, Age: %d, Location: %s\n", 
            database[index].name, 
            database[index].age, 
            database[index].location);
    } else {
        printf("Invalid index!\n");
    }
}

void loadDatabase() {
    // This function could potentially load from a file in a real scenario
    // Here we just create some example data

    addSurvivor("Ranger", 34, "Wasteland");
    addSurvivor("Scout", 28, "Ruins");
    addSurvivor("Voyager", 45, "Desert");
    addSurvivor("Hunter", 25, "Forest");
    addSurvivor("Medic", 22, "Safe Zone");
}

int main() {
    printf("Welcome to the Post-Apocalyptic Survivor Database System!\n");

    loadDatabase(); // Load some survivors into the database
    sortIndex(); // Sort the index based on names

    char command[10];
    while (1) {
        printf("\nEnter action (add, search, display, quit): ");
        scanf("%s", command);

        if (strcmp(command, "add") == 0) {
            char name[50], location[50];
            int age;
            printf("Enter Survivor Name: ");
            scanf("%s", name);
            printf("Enter Survivor Age: ");
            scanf("%d", &age);
            printf("Enter Survivor Location: ");
            scanf("%s", location);
            addSurvivor(name, age, location);

        } else if (strcmp(command, "search") == 0) {
            char name[50];
            printf("Enter Survivor Name: ");
            scanf("%s", name);
            int index = searchSurvivor(name);
            if (index != -1) {
                printf("Survivor found: ");
                displaySurvivor(index);
            } else {
                printf("Survivor %s not found.\n", name);
            }

        } else if (strcmp(command, "display") == 0) {
            printf("\n--- All Survivors ---\n");
            for (int i = 0; i < survivorCount; i++) {
                displaySurvivor(i);
            }

        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting the Survivor Database.\n");
            break;

        } else {
            printf("Invalid command! Please try again.\n");
        }
    }

    return 0;
}