//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESOURCES 10
#define MAX_SURVIVORS 5
#define NAME_LENGTH 30

// Define a structure for resources
typedef struct {
    char name[NAME_LENGTH];
    int quantity;
} Resource;

// Define a structure for survivors
typedef struct {
    char name[NAME_LENGTH];
    int health;
    int skill_level;
} Survivor;

// Function declarations
void initializeResources(Resource resources[], int count);
void displayResources(const Resource resources[], int count);
void gatherResource(Resource resources[], int count, Survivor survivors[], int survivor_count);
void useResource(Resource resources[], int count);
void displaySurvivors(const Survivor survivors[], int count);
void manageHealth(Survivor *survivor);

int main() {
    Resource resources[MAX_RESOURCES];
    Survivor survivors[MAX_SURVIVORS] = {
        {"Alice", 100, 5},
        {"Bob", 100, 4},
        {"Charlie", 100, 3},
        {"Diana", 100, 2},
        {"Ethan", 100, 1}
    };
    int resource_count = 5;
    int action;

    initializeResources(resources, resource_count);

    while (1) {
        printf("\n--- Post-Apocalyptic Resource Management ---\n");
        displayResources(resources, resource_count);
        displaySurvivors(survivors, MAX_SURVIVORS);
        
        printf("\nChoose an action:\n");
        printf("1. Gather Resources\n");
        printf("2. Use Resources\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &action);

        switch (action) {
            case 1:
                gatherResource(resources, resource_count, survivors, MAX_SURVIVORS);
                break;

            case 2:
                useResource(resources, resource_count);
                break;

            case 3:
                printf("Survivors are leaving...\n");
                exit(0);
                break;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}

// Initialize resources with default values
void initializeResources(Resource resources[], int count) {
    strncpy(resources[0].name, "Canned Food", NAME_LENGTH);
    resources[0].quantity = 50;
    
    strncpy(resources[1].name, "Water Bottles", NAME_LENGTH);
    resources[1].quantity = 20;

    strncpy(resources[2].name, "First Aid Kits", NAME_LENGTH);
    resources[2].quantity = 10;

    strncpy(resources[3].name, "Ammunition", NAME_LENGTH);
    resources[3].quantity = 100;

    strncpy(resources[4].name, "Firewood", NAME_LENGTH);
    resources[4].quantity = 30;
}

// Display available resources
void displayResources(const Resource resources[], int count) {
    printf("\nAvailable Resources:\n");
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", resources[i].name, resources[i].quantity);
    }
}

// Simulate gathering resources
void gatherResource(Resource resources[], int count, Survivor survivors[], int survivor_count) {
    printf("Gathering resources... Choose a resource (0-%d): ", count - 1);
    int resource_index;
    scanf("%d", &resource_index);

    if (resource_index >= 0 && resource_index < count) {
        int gathered = rand() % 10 + 1; // Gather between 1 and 10
        resources[resource_index].quantity += gathered;
        printf("Gathered %d of %s!\n", gathered, resources[resource_index].name);
    } else {
        printf("Invalid resource index.\n");
    }
}

// Simulate using resources
void useResource(Resource resources[], int count) {
    printf("Using resources... Choose a resource (0-%d): ", count - 1);
    int resource_index;
    scanf("%d", &resource_index);

    if (resource_index >= 0 && resource_index < count && resources[resource_index].quantity > 0) {
        int used = rand() % 5 + 1; // Use between 1 and 5
        if (resources[resource_index].quantity >= used) {
            resources[resource_index].quantity -= used;
            printf("Used %d of %s!\n", used, resources[resource_index].name);
        } else {
            printf("Not enough %s available!\n", resources[resource_index].name);
        }
    } else {
        printf("Invalid resource index or no resource available.\n");
    }
}

// Display survivors' health and skills
void displaySurvivors(const Survivor survivors[], int count) {
    printf("\nSurvivors:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - Health: %d, Skill Level: %d\n", survivors[i].name, survivors[i].health, survivors[i].skill_level);
    }
}

// Manage health of a survivor
void manageHealth(Survivor *survivor) {
    if (survivor->health < 100) {
        survivor->health += 10; // Heal a survivor
        if (survivor->health > 100) survivor->health = 100;
        printf("%s has healed, health is now %d.\n", survivor->name, survivor->health);
    }
}