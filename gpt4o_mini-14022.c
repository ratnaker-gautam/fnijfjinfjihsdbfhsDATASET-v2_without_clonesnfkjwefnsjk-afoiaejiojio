//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_APPS 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int bootTime;  // In milliseconds
} Application;

Application appList[MAX_APPS];
int appCount = 0;

void addApplication(const char* name, int bootTime) {
    if (appCount < MAX_APPS) {
        strncpy(appList[appCount].name, name, NAME_LENGTH);
        appList[appCount].bootTime = bootTime;
        appCount++;
    } else {
        printf("Maximum application limit reached!\n");
    }
}

int compareBootTime(const void* a, const void* b) {
    Application* appA = (Application*)a;
    Application* appB = (Application*)b;
    return appA->bootTime - appB->bootTime;
}

void optimizeBootOrder() {
    qsort(appList, appCount, sizeof(Application), compareBootTime);
}

void displayBootOrder() {
    printf("\nOptimized boot order:\n");
    for (int i = 0; i < appCount; i++) {
        printf("%d: %s (Boot time: %d ms)\n", i + 1, appList[i].name, appList[i].bootTime);
    }
}

void simulateBootProcess() {
    printf("\nSimulating boot process...\n");
    for (int i = 0; i < appCount; i++) {
        printf("Booting %s... ", appList[i].name);
        for (int j = 0; j < appList[i].bootTime; j += 100) {
            struct timespec ts = {0, 100000000}; // Sleep for 100 ms
            nanosleep(&ts, NULL);
            printf("#");
        }
        printf(" Done!\n");
    }
}

int main() {
    // Adding predefined applications
    addApplication("App1", 1500);
    addApplication("App2", 900);
    addApplication("App3", 2000);
    addApplication("App4", 1200);
    addApplication("App5", 800);

    // Display initial list
    printf("Initial application list:\n");
    displayBootOrder();

    // Optimizing boot order
    optimizeBootOrder();

    // Display optimized list
    displayBootOrder();

    // Simulate boot process
    simulateBootProcess();

    return 0;
}