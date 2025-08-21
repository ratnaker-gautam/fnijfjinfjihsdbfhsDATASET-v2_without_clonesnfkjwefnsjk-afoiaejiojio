//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <time.h>

#define MAX_SERVICES 100

typedef struct {
    char name[50];
    int priority;
    int status;  // 0 = stopped, 1 = running
} Service;

Service services[MAX_SERVICES];
int serviceCount = 0;

void addService(const char *name, int priority) {
    if (serviceCount < MAX_SERVICES) {
        strncpy(services[serviceCount].name, name, sizeof(services[serviceCount].name) - 1);
        services[serviceCount].name[sizeof(services[serviceCount].name) - 1] = '\0';
        services[serviceCount].priority = priority;
        services[serviceCount].status = 0;  // Initially not running
        serviceCount++;
    }
}

void startService(int index) {
    if (index >= 0 && index < serviceCount && services[index].status == 0) {
        services[index].status = 1;
        printf("Service '%s' is now running.\n", services[index].name);
    } else {
        printf("Service '%s' is already running or invalid index.\n", services[index].name);
    }
}

void stopService(int index) {
    if (index >= 0 && index < serviceCount && services[index].status == 1) {
        services[index].status = 0;
        printf("Service '%s' has been stopped.\n", services[index].name);
    } else {
        printf("Service '%s' is already stopped or invalid index.\n", services[index].name);
    }
}

void optimizeBoot() {
    // Simulating optimization logic
    printf("Optimizing boot sequence...\n");
    sleep(1); // Simulate some operation delay

    for (int i = 0; i < serviceCount; i++) {
        if (services[i].status == 0) {
            startService(i);
        }
    }

    printf("All services are now running. Boot optimization complete!\n");
}

void displayServices() {
    printf("\nCurrent Services Status:\n");
    for (int i = 0; i < serviceCount; i++) {
        printf(" [%d] %s - Priority: %d - Status: %s\n", i, 
            services[i].name, 
            services[i].priority, 
            services[i].status ? "Running" : "Stopped");
    }
}

void initializeBootServices() {
    // Adding mock services with different priorities
    addService("NetworkManager", 1);
    addService("CronService", 3);
    addService("SSHServer", 2);
    addService("DatabaseService", 4);
    addService("WebServer", 5);
}

int main() {
    struct sysinfo si;
    if (sysinfo(&si) != 0) {
        fprintf(stderr, "sysinfo error\n");
        return EXIT_FAILURE;
    }

    printf("System Boot Optimizer\n");
    printf("System Uptime: %ld days %ld hours %ld minutes %ld seconds\n",
        si.uptime / 86400, (si.uptime / 3600) % 24, (si.uptime / 60) % 60, si.uptime % 60);

    initializeBootServices();

    // Show initial status
    displayServices();

    // Start boot optimization
    optimizeBoot();

    // Final status review
    displayServices();

    return EXIT_SUCCESS;
}