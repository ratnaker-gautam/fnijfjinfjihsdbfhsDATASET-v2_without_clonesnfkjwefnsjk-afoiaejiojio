//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPS 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    time_t last_used;
    int boot_priority; // Lower number = Higher priority
} Application;

void initializeApps(Application apps[]);
void displayApps(Application apps[], int count);
void optimizeBootSequence(Application apps[], int count);
void sortByPriority(Application apps[], int count);

int main() {
    Application apps[MAX_APPS];
    int app_count = MAX_APPS;

    // Step 1: Initialize applications with some dummy data
    initializeApps(apps);

    // Step 2: Display the applications before optimization
    printf("Applications before optimization:\n");
    displayApps(apps, app_count);

    // Step 3: Optimize the boot sequence
    optimizeBootSequence(apps, app_count);

    // Step 4: Display the applications after optimization
    printf("\nApplications after optimization:\n");
    displayApps(apps, app_count);

    return 0;
}

void initializeApps(Application apps[]) {
    // Seed the random number generator
    srand(time(NULL));

    // Sample application names
    const char *sample_apps[] = {
        "Web Browser", "Text Editor", "File Explorer", "Media Player", 
        "Email Client", "IDE", "Virtual Machine", "Game", "Chat App", "Spreadsheet"
    };

    for (int i = 0; i < MAX_APPS; i++) {
        strncpy(apps[i].name, sample_apps[i], NAME_LENGTH);
        apps[i].last_used = time(NULL) - (rand() % 10000); // Random last used time
        apps[i].boot_priority = rand() % 10; // Random initial boot priority
    }
}

void displayApps(Application apps[], int count) {
    printf("%-20s %-20s %s\n", "Application", "Last Used", "Priority");
    for (int i = 0; i < count; i++) {
        char time_str[30];
        strftime(time_str, sizeof(time_str), "%Y-%m-%d %H:%M:%S", localtime(&apps[i].last_used));
        printf("%-20s %-20s %d\n", apps[i].name, time_str, apps[i].boot_priority);
    }
}

void optimizeBootSequence(Application apps[], int count) {
    // Step 1: Sort applications first by boot priority and then by last used time
    sortByPriority(apps, count);
    
    // Step 2: Set boot priority based on last used time
    for (int i = 0; i < count; i++) {
        if (apps[i].last_used < (time(NULL) - 3600)) { // If not used in the last hour, lower priority
            apps[i].boot_priority += 5;
        } else {
            apps[i].boot_priority -= 1; // Most recently used apps gain priority
        }
        if (apps[i].boot_priority < 0) {
            apps[i].boot_priority = 0; // Reset priority if negative
        }
    }
    
    // Step 3: Re-sort based on updated priorities
    sortByPriority(apps, count);
}

void sortByPriority(Application apps[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (apps[j].boot_priority > apps[j + 1].boot_priority) {
                // Swap
                Application temp = apps[j];
                apps[j] = apps[j + 1];
                apps[j + 1] = temp;
            }
        }
    }
}