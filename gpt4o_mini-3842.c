//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void display_intro() {
    printf("Welcome to the Galactic Space Adventure!\n");
    printf("You are the captain of the Starship Argo, exploring the mysterious regions of the galaxy.\n");
    printf("Your mission is to gather resources, encounter extraterrestrial life, and return home safely.\n");
    printf("May the stars guide you!\n\n");
}

int encounter_alien() {
    srand(time(0));
    return rand() % 2; // Randomly return 0 (no encounter) or 1 (alien encounter)
}

void gather_resources(int *resources) {
    srand(time(0));
    int found = rand() % 10 + 1; // Randomly find between 1 to 10 resources
    *resources += found;
    printf("You gathered %d resources! Total resources: %d\n", found, *resources);
}

void ship_status(int resources) {
    printf("\nShip Status Report:\n");
    printf("Current Resources: %d\n", resources);
    printf("-------------------------\n");
}

void display_menu() {
    printf("What would you like to do?\n");
    printf("1. Gather Resources\n");
    printf("2. Explore Unknown Regions\n");
    printf("3. Check Ship Status\n");
    printf("4. Return Home\n");
    printf("Please enter your choice: ");
}

int main() {
    int resources = 0;
    char choice[10];

    display_intro();

    while (1) {
        display_menu();
        fgets(choice, sizeof(choice), stdin);

        if (strncmp(choice, "1", 1) == 0) {
            gather_resources(&resources);
        } else if (strncmp(choice, "2", 1) == 0) {
            printf("Exploring unknown regions...\n");
            if (encounter_alien()) {
                printf("An alien ship has appeared!\n");
                printf("You must decide to either communicate or flee!\n");
                printf("1. Communicate\n");
                printf("2. Flee\n");
                fgets(choice, sizeof(choice), stdin);
                if (strncmp(choice, "1", 1) == 0) {
                    printf("You communicated successfully! The aliens offered you advanced technology!\n");
                    resources += 15; // Gaining more resources in case of successful encounter
                } else {
                    printf("You fled successfully! However, you lost some resources in the process.\n");
                    resources -= 5;
                }
                if (resources < 0) resources = 0; // Ensure resources don't go negative
            } else {
                printf("No alien encounters in this region.\n");
            }
        } else if (strncmp(choice, "3", 1) == 0) {
            ship_status(resources);
        } else if (strncmp(choice, "4", 1) == 0) {
            printf("You have chosen to return home.\n");
            if (resources > 0) {
                printf("You return triumphantly with %d resources!\n", resources);
            } else {
                printf("You return empty-handed, but safe!\n");
            }
            printf("Thank you for playing the Galactic Space Adventure!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }

    return 0;
}