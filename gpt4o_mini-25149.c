//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/sysinfo.h>
#include <pthread.h>
#include <time.h>

#define MAX_BOOT_SERVICES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int priority;
    int duration; // in milliseconds
} BootService;

typedef struct {
    BootService services[MAX_BOOT_SERVICES];
    int count;
} BootOptimizer;

void *run_service(void *arg) {
    BootService *service = (BootService *)arg;
    printf("Starting service: %s\n", service->name);
    usleep(service->duration * 1000); // Convert to microseconds
    printf("Service %s completed in %d ms\n", service->name, service->duration);
    return NULL;
}

void sort_services(BootOptimizer *optimizer) {
    for (int i = 0; i < optimizer->count - 1; i++) {
        for (int j = 0; j < optimizer->count - i - 1; j++) {
            if (optimizer->services[j].priority > optimizer->services[j + 1].priority) {
                BootService temp = optimizer->services[j];
                optimizer->services[j] = optimizer->services[j + 1];
                optimizer->services[j + 1] = temp;
            }
        }
    }
}

void display_services(BootOptimizer *optimizer) {
    printf("Boot Services to optimize:\n");
    for (int i = 0; i < optimizer->count; i++) {
        printf("Service: %-20s | Priority: %-5d | Duration: %-5d ms\n", 
                optimizer->services[i].name, 
                optimizer->services[i].priority, 
                optimizer->services[i].duration);
    }
}

int main() {
    BootOptimizer optimizer;
    optimizer.count = 0;

    // Sample boot services
    strcpy(optimizer.services[optimizer.count++].name, "Load kernel");
    optimizer.services[0].priority = 1;
    optimizer.services[0].duration = 200;

    strcpy(optimizer.services[optimizer.count++].name, "Initialize device drivers");
    optimizer.services[1].priority = 2;
    optimizer.services[1].duration = 300;

    strcpy(optimizer.services[optimizer.count++].name, "Mount filesystem");
    optimizer.services[2].priority = 3;
    optimizer.services[2].duration = 150;

    strcpy(optimizer.services[optimizer.count++].name, "Start login services");
    optimizer.services[3].priority = 4;
    optimizer.services[3].duration = 250;

    // Sort services based on priority
    sort_services(&optimizer);
    display_services(&optimizer);

    pthread_t threads[MAX_BOOT_SERVICES];
    for (int i = 0; i < optimizer.count; i++) {
        pthread_create(&threads[i], NULL, run_service, (void *)&optimizer.services[i]);
    }

    for (int i = 0; i < optimizer.count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All services completed successfully!\n");
    return 0;
}