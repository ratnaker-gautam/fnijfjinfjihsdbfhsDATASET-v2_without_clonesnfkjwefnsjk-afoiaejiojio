//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOCATIONS 5
#define NAME_LENGTH 30
#define MEMORY_MAX 5

typedef struct {
    char name[NAME_LENGTH];
    char memories[MEMORY_MAX][100];
    int memory_count;
} RomanticPartner;

void travelToLocation(char *location) {
    printf("You have traveled to a beautiful %s!\n", location);
}

void createMemory(RomanticPartner *partner, char *memory) {
    if (partner->memory_count < MEMORY_MAX) {
        strcpy(partner->memories[partner->memory_count++], memory);
        printf("You created a beautiful memory: '%s'\n", memory);
    } else {
        printf("You have reached the limit of memories with %s!\n", partner->name);
    }
}

void displayMemories(RomanticPartner *partner) {
    printf("\nYour memories with %s:\n", partner->name);
    for (int i = 0; i < partner->memory_count; i++) {
        printf("- %s\n", partner->memories[i]);
    }
}

void romanticAdventure() {
    RomanticPartner partner;
    strcpy(partner.name, "Alex");
    partner.memory_count = 0;

    char *locations[MAX_LOCATIONS] = {
        "Paris",
        "Venice",
        "Kyoto",
        "Santorini",
        "Prague"
    };

    int choice;
    char memory[100];

    printf("Welcome to the Romantic Time Travel Simulator!\n");
    printf("You will create unforgettable memories with your partner: %s.\n", partner.name);
    printf("You can travel to the following locations:\n");

    for (int i = 0; i < MAX_LOCATIONS; i++) {
        printf("%d. %s\n", i + 1, locations[i]);
    }

    while (1) {
        printf("\nEnter the number of the location you'd like to travel to (0 to exit): ");
        scanf("%d", &choice);

        if (choice == 0) {
            printf("Thank you for using the Romantic Time Travel Simulator! Goodbye!\n");
            break;
        } else if (choice < 1 || choice > MAX_LOCATIONS) {
            printf("Invalid choice. Please choose a valid location.\n");
            continue;
        }

        travelToLocation(locations[choice - 1]);

        printf("What memory would you like to create here? ");
        getchar(); // To consume the newline character left by scanf
        fgets(memory, 100, stdin);
        memory[strcspn(memory, "\n")] = 0; // Remove newline character

        createMemory(&partner, memory);
        displayMemories(&partner);
    }
}

int main() {
    romanticAdventure();
    return 0;
}