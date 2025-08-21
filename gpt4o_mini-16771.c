//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_APPS 10
#define MAX_NAME_LENGTH 50
#define MAX_BOOST_OPTIONS 5

typedef struct Application {
    char name[MAX_NAME_LENGTH];
    int startupTime; // Time in milliseconds
} Application;

int appCount = 0;
Application apps[MAX_APPS];

void addApplication(const char *name, int startupTime) {
    if (appCount < MAX_APPS) {
        strncpy(apps[appCount].name, name, MAX_NAME_LENGTH);
        apps[appCount].startupTime = startupTime;
        appCount++;
    } else {
        printf("Cannot add more applications! Max limit reached.\n");
    }
}

void displayApplications() {
    printf("Applications Loaded:\n");
    for (int i = 0; i < appCount; i++) {
        printf(" %d. %s (Startup Time: %d ms)\n", i + 1, apps[i].name, apps[i].startupTime);
    }
}

void quickBootOption() {
    printf("\n*** Quick Boot Option Activated! ***\n");
    for (int i = 0; i < appCount; i++) {
        if (apps[i].startupTime > 1000) {
            apps[i].startupTime *= 0.75; // Speed up by 25%
            printf(" Boosting %s startup time to %d ms\n", apps[i].name, apps[i].startupTime);
        }
    }
    printf("\n*** Quick Boot Option Complete! ***\n");
}

void disableUnnecessaryAppsOption() {
    printf("\n*** Disable Unnecessary Applications ***\n");
    printf("Select applications to disable (1 to %d, 0 for none):\n", appCount);
    for (int i = 0; i < appCount; i++) {
        printf(" %d. %s\n", i + 1, apps[i].name);
    }

    int choice;
    while (1) {
        printf("Enter your choice (App Index): ");
        scanf("%d", &choice);
        if (choice == 0) break;
        if (choice > 0 && choice <= appCount) {
            printf(" Disabling %s...\n", apps[choice - 1].name);
            apps[choice - 1].startupTime = 0; // Effectively disables the application
        } else {
            printf(" Invalid choice! Try again.\n");
        }
    }
    printf("*** Application Disabling Complete! ***\n");
}

void reallocateResourcesOption() {
    printf("\n*** Reallocating Resources! ***\n");
    for (int i = 0; i < appCount; i++) {
        if (apps[i].startupTime <= 500) {
            printf(" Allocating more resources to %s!\n", apps[i].name);
            apps[i].startupTime /= 2; // Optimize startup time further
            printf(" New Startup Time: %d ms\n", apps[i].startupTime);
        }
    }
    printf("*** Resource Reallocation Complete! ***\n");
}

void runBootOptimizer() {
    printf("Boot Optimizer Ready!\n");
    printf("What optimization would you like to apply?\n");
    printf("1. Quick Boot Optimization\n");
    printf("2. Disable Unnecessary Applications\n");
    printf("3. Reallocate Resources\n");

    int option;
    printf("Enter your choice: ");
    scanf("%d", &option);

    switch (option) {
        case 1: quickBootOption(); break;
        case 2: disableUnnecessaryAppsOption(); break;
        case 3: reallocateResourcesOption(); break;
        default: printf("Invalid option! Please try again.\n"); break;
    }
}

int main() {
    // Load some sample applications
    addApplication("Browser", 1500);
    addApplication("Music Player", 1200);
    addApplication("Image Editor", 800);
    addApplication("Text Editor", 600);
    addApplication("Game Launcher", 2000);

    printf("Welcome to the Boot Optimizer!\n");
    displayApplications();
  
    runBootOptimizer();

    printf("\nBoot Optimization Process Completed!\n");
    printf("Final Application Status:\n");
    displayApplications();

    return 0;
}