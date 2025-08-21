//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ERA 5

typedef struct {
    char name[50];
    char funFact[256];
} Era;

void displayMenu() {
    printf("\nWelcome to the C Time Travel Simulator!\n");
    printf("Choose a historical era to travel to:\n");
    printf("1. The Age of Dinosaurs\n");
    printf("2. Ancient Egypt\n");
    printf("3. The Renaissance\n");
    printf("4. The Industrial Revolution\n");
    printf("5. The Space Age\n");
    printf("0. Exit\n");
    printf("Enter your choice (0-%d): ", MAX_ERA);
}

void initializeEras(Era *eras) {
    strcpy(eras[0].name, "The Age of Dinosaurs");
    strcpy(eras[0].funFact, "Did you know that the T-Rex's bite force was powerful enough to crush bones?");

    strcpy(eras[1].name, "Ancient Egypt");
    strcpy(eras[1].funFact, "The Egyptians used a calendar developed by counting the lunar cycles - quite advanced for their time!");

    strcpy(eras[2].name, "The Renaissance");
    strcpy(eras[2].funFact, "Leonardo da Vinci painted the famous 'Mona Lisa' during this vibrant era of art and culture.");

    strcpy(eras[3].name, "The Industrial Revolution");
    strcpy(eras[3].funFact, "The steam engine was a game-changer, sparking a wave of innovation and industry.");

    strcpy(eras[4].name, "The Space Age");
    strcpy(eras[4].name, "The Apollo 11 mission led to the first humans landing on the Moon in 1969, a giant leap for mankind!");
}

void travelToEra(Era *eras, int choice) {
    if (choice >= 0 && choice < MAX_ERA) {
        printf("\n*** You have traveled to the %s! ***\n", eras[choice].name);
        printf("Did you know? %s\n", eras[choice].funFact);
    } else if (choice == 0) {
        printf("Thank you for using the C Time Travel Simulator! Safe travels!\n");
    } else {
        printf("Invalid choice. Please select a correct option!\n");
    }
}

int main() {
    Era eras[MAX_ERA];
    int choice = -1;

    initializeEras(eras);

    while (choice != 0) {
        displayMenu();
        scanf("%d", &choice);
        travelToEra(eras, choice - 1); // Adjusting for 0-based index
    }

    return 0;
}