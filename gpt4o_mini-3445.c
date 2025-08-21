//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SURVIVORS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    int health;
    int resources; // Resource level from 0 to 100
    char skills[3][20]; // Array of skills
} Survivor;

typedef struct {
    Survivor survivors[MAX_SURVIVORS];
    int count;
} Settlement;

// Function declarations
void addSurvivor(Settlement *settlement);
void displaySurvivors(const Settlement *settlement);
void sortSurvivorsByResources(Settlement *settlement);
void saveData(const Settlement *settlement);
void loadData(Settlement *settlement);
void survivalStatus(const Settlement *settlement);
void randomEvent(Settlement *settlement);

int main() {
    Settlement settlement = {{0}, 0};
    int choice;
    
    loadData(&settlement);

    do {
        printf("\n*** Post-Apocalyptic Survivor Settlement ***\n");
        printf("1. Add Survivor\n");
        printf("2. Display Survivors\n");
        printf("3. Sort Survivors by Resources\n");
        printf("4. Save Data\n");
        printf("5. Check Survival Status\n");
        printf("6. Encounter Random Event\n");
        printf("7. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addSurvivor(&settlement);
                break;
            case 2:
                displaySurvivors(&settlement);
                break;
            case 3:
                sortSurvivorsByResources(&settlement);
                break;
            case 4:
                saveData(&settlement);
                break;
            case 5:
                survivalStatus(&settlement);
                break;
            case 6:
                randomEvent(&settlement);
                break;
            case 7:
                saveData(&settlement);
                printf("Exiting... Stay safe out there!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 7);

    return 0;
}

void addSurvivor(Settlement *settlement) {
    if (settlement->count >= MAX_SURVIVORS) {
        printf("Survivor limit reached!\n");
        return;
    }
    
    Survivor newSurvivor;

    printf("Enter name of the survivor: ");
    scanf("%s", newSurvivor.name);
    printf("Enter age of the survivor: ");
    scanf("%d", &newSurvivor.age);
    printf("Enter health level (1-100): ");
    scanf("%d", &newSurvivor.health);
    printf("Enter resource level (0-100): ");
    scanf("%d", &newSurvivor.resources);
    
    // Assign some random skills
    const char *availableSkills[] = {"Spear Master", "Hunter", "Medic", "Builder", "Gardener", "Sitter"};
    for (int i = 0; i < 3; i++) {
        strcpy(newSurvivor.skills[i], availableSkills[rand() % 6]);
    }

    settlement->survivors[settlement->count++] = newSurvivor;
    printf("Survivor added successfully!\n");
}

void displaySurvivors(const Settlement *settlement) {
    if (settlement->count == 0) {
        printf("No survivors to display.\n");
        return;
    }
    
    printf("List of Survivors:\n");
    for (int i = 0; i < settlement->count; i++) {
        printf("Name: %s | Age: %d | Health: %d | Resources: %d\n", 
            settlement->survivors[i].name, 
            settlement->survivors[i].age, 
            settlement->survivors[i].health, 
            settlement->survivors[i].resources);
    }
}

void sortSurvivorsByResources(Settlement *settlement) {
    for (int i = 0; i < settlement->count - 1; i++) {
        for (int j = i + 1; j < settlement->count; j++) {
            if (settlement->survivors[i].resources < settlement->survivors[j].resources) {
                Survivor temp = settlement->survivors[i];
                settlement->survivors[i] = settlement->survivors[j];
                settlement->survivors[j] = temp;
            }
        }
    }
    printf("Survivors sorted by their resources!\n");
}

void saveData(const Settlement *settlement) {
    FILE *file = fopen("settlement_data.txt", "w");
    if (!file) {
        printf("Could not save data.\n");
        return;
    }
    
    for (int i = 0; i < settlement->count; i++) {
        fprintf(file, "%s %d %d %d\n", settlement->survivors[i].name, 
                settlement->survivors[i].age, 
                settlement->survivors[i].health, 
                settlement->survivors[i].resources);
    }

    fclose(file);
    printf("Data saved successfully!\n");
}

void loadData(Settlement *settlement) {
    FILE *file = fopen("settlement_data.txt", "r");
    if (!file) {
        printf("No previous data found. Starting fresh!\n");
        return;
    }
    
    while (fscanf(file, "%s %d %d %d", 
                  settlement->survivors[settlement->count].name, 
                  &settlement->survivors[settlement->count].age,
                  &settlement->survivors[settlement->count].health, 
                  &settlement->survivors[settlement->count].resources) != EOF) {
        settlement->count++;
    }
    fclose(file);
    printf("Data loaded successfully!\n");
}

void survivalStatus(const Settlement *settlement) {
    printf("Checking settlement status...\n");
    int totalResources = 0;
    for (int i = 0; i < settlement->count; i++) {
        totalResources += settlement->survivors[i].resources;
    }
    printf("Total resources in settlement: %d\n", totalResources);
}

void randomEvent(Settlement *settlement) {
    srand(time(0));
    int event = rand() % 3; // Three random events

    switch (event) {
        case 0:
            printf("A supply drop has landed! Each survivor gains 20 resources.\n");
            for (int i = 0; i < settlement->count; i++) {
                settlement->survivors[i].resources += 20;
                if (settlement->survivors[i].resources > 100) {
                    settlement->survivors[i].resources = 100; // Cap at 100
                }
            }
            break;
        case 1:
            printf("A mutated beast attacked! Each survivor loses 15 health.\n");
            for (int i = 0; i < settlement->count; i++) {
                settlement->survivors[i].health -= 15;
                if (settlement->survivors[i].health < 0) {
                    settlement->survivors[i].health = 0; // Minimum health is 0
                }
            }
            break;
        case 2:
            printf("A thriving garden was discovered, each survivor gains 10 resources and health.\n");
            for (int i = 0; i < settlement->count; i++) {
                settlement->survivors[i].resources += 10;
                settlement->survivors[i].health += 10;
                if (settlement->survivors[i].resources > 100) {
                    settlement->survivors[i].resources = 100;
                }
                if (settlement->survivors[i].health > 100) {
                    settlement->survivors[i].health = 100;
                }
            }
            break;
    }
}