//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_APPS 50
#define MAX_NAME_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int loadTime; // load time in milliseconds
} Application;

typedef struct {
    Application apps[MAX_APPS];
    int count;
} BootOptimizer;

void initializeOptimizer(BootOptimizer *bo) {
    bo->count = 0;
    printf("Boot Optimizer Initialized. Ready to add applications!\n");
}

void addApplication(BootOptimizer *bo, const char *name, int loadTime) {
    if (bo->count < MAX_APPS) {
        strncpy(bo->apps[bo->count].name, name, MAX_NAME_LENGTH);
        bo->apps[bo->count].loadTime = loadTime;
        bo->count++;
        printf("Added application: %s, Load Time: %d ms\n", name, loadTime);
    } else {
        printf("Maximum application limit reached!\n");
    }
}

void sortApplications(BootOptimizer *bo) {
    for (int i = 0; i < bo->count - 1; i++) {
        for (int j = 0; j < bo->count - i - 1; j++) {
            if (bo->apps[j].loadTime > bo->apps[j + 1].loadTime) {
                Application temp = bo->apps[j];
                bo->apps[j] = bo->apps[j + 1];
                bo->apps[j + 1] = temp;
            }
        }
    }
    printf("Applications sorted by load time.\n");
}

void displayApplications(const BootOptimizer *bo) {
    printf("\n--- Applications and Load Times ---\n");
    for (int i = 0; i < bo->count; i++) {
        printf("%s: %d ms\n", bo->apps[i].name, bo->apps[i].loadTime);
    }
    printf("------------------------------------\n");
}

void optimizeBoot(BootOptimizer *bo) {
    printf("Optimizing boot sequence...\n");
    sortApplications(bo);
    displayApplications(bo);

    printf("Boot sequence optimization completed! You can now boot faster!\n");
}

void randomizeLoadTimes(BootOptimizer *bo) {
    srand(time(NULL));
    for (int i = 0; i < bo->count; i++) {
        int randomTime = rand() % 1000 + 100; // Load time between 100 and 1100 ms
        bo->apps[i].loadTime = randomTime;
        printf("Updated %s to Load Time: %d ms\n", bo->apps[i].name, randomTime);
    }
}

void simulateBoot(BootOptimizer *bo) {
    printf("Simulating Boot Process...\n");
    clock_t start = clock();
    
    for (int i = 0; i < bo->count; i++) {
        printf("Loading %s...\n", bo->apps[i].name);
        // Simulate loading time
        int simulatedLoadTime = bo->apps[i].loadTime; // in ms
        usleep(simulatedLoadTime * 1000); // converting to microseconds
        printf("%s loaded in %d ms\n", bo->apps[i].name, simulatedLoadTime);
    }
    
    clock_t end = clock();
    double totalTime = (double)(end - start) / CLOCKS_PER_SEC * 1000; // Total boot time in ms
    printf("Total Boot Time: %.2f ms\n", totalTime);
}

int main() {
    BootOptimizer myOptimizer;
    initializeOptimizer(&myOptimizer);
    
    addApplication(&myOptimizer, "System Service", 300);
    addApplication(&myOptimizer, "File Explorer", 500);
    addApplication(&myOptimizer, "Web Browser", 700);
    addApplication(&myOptimizer, "Text Editor", 200);
    
    randomizeLoadTimes(&myOptimizer);
    
    optimizeBoot(&myOptimizer);
    
    simulateBoot(&myOptimizer);
    
    return 0;
}