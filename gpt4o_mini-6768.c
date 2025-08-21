//GPT-4o-mini DATASET v1.0 Category: Time Travel Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TRAJECTORIES 5

typedef struct {
    char era[MAX_TRAJECTORIES][50];
} TimeMachine;

void displayMenu() {
    printf("\n------------------ Time Travel Simulator ------------------\n");
    printf("1. Travel to the Past\n");
    printf("2. Travel to the Future\n");
    printf("3. List Available Eras\n");
    printf("4. Exit\n");
    printf("-----------------------------------------------------------\n");
}

void travelToEra(TimeMachine *tm, int choice) {
    if (choice < 1 || choice > MAX_TRAJECTORIES) {
        printf("Invalid choice. Please select a valid era.\n");
        return;
    }
    
    printf("You have traveled to the %s!\n", tm->era[choice - 1]);
}

void listEras(TimeMachine *tm) {
    printf("Available Eras:\n");
    for (int i = 0; i < MAX_TRAJECTORIES; i++) {
        printf("%d. %s\n", i + 1, tm->era[i]);
    }
}

void setupTimeMachine(TimeMachine *tm) {
    strcpy(tm->era[0], "Jurassic Period (65 million years ago)");
    strcpy(tm->era[1], "Ancient Egypt (5000 years ago)");
    strcpy(tm->era[2], "Renaissance (15th century)");
    strcpy(tm->era[3], "Industrial Revolution (18th century)");
    strcpy(tm->era[4], "Futuristic City (3000 AD)");
}

int main() {
    TimeMachine tm;
    setupTimeMachine(&tm);
    
    int choice;
    
    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                listEras(&tm);
                printf("Select an era to travel to (1-%d): ", MAX_TRAJECTORIES);
                int era_choice;
                scanf("%d", &era_choice);
                travelToEra(&tm, era_choice);
                break;
                
            case 2:
                printf("You have traveled to the Future! What's there?\n");
                // Add any futuristic choices or details if desired here
                printf("Explore futuristic technology and lifestyle in 3000 AD!\n");
                break;
                
            case 3:
                listEras(&tm);
                break;
                
            case 4:
                printf("Thank you for using the Time Travel Simulator. Safe travels!\n");
                exit(0);
                
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    
    return 0;
}