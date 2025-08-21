//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <signal.h>

#define MAX_BOOT_SERVICES 10
#define MAX_NAME_LENGTH 50
#define MAX_TIME_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int duration; // Time it takes to boot this service in seconds
} BootService;

BootService services[MAX_BOOT_SERVICES];
int service_count = 0;

pthread_mutex_t lock;

void* boot_service(void* arg) {
    BootService* service = (BootService*)arg;
    printf("Starting service: %s\n", service->name);
    sleep(service->duration); // Simulate service boot time
    printf("Service %s has completed in %d seconds.\n", service->name, service->duration);
    return NULL;
}

void register_service(const char* name, int duration) {
    if (service_count >= MAX_BOOT_SERVICES) {
        fprintf(stderr, "Maximum service limit reached!\n");
        return;
    }

    pthread_mutex_lock(&lock);
    strncpy(services[service_count].name, name, MAX_NAME_LENGTH);
    services[service_count].duration = duration;
    service_count++;
    pthread_mutex_unlock(&lock);
}

void start_boot() {
    pthread_t threads[MAX_BOOT_SERVICES];
    for (int i = 0; i < service_count; i++) {
        if (pthread_create(&threads[i], NULL, boot_service, (void*)&services[i]) != 0) {
            fprintf(stderr, "Error creating thread for service %s\n", services[i].name);
            exit(EXIT_FAILURE);
        }
    }

    for (int i = 0; i < service_count; i++) {
        pthread_join(threads[i], NULL);
    }
}

void display_services() {
    printf("\nRegistered Boot Services:\n");
    printf("Service Name\tDuration (seconds)\n");
    printf("---------------------------------------\n");
    for (int i = 0; i < service_count; i++) {
        printf("%s\t\t%d\n", services[i].name, services[i].duration);
    }
    printf("---------------------------------------\n");
}

void optimize_services() {
    // Simple optimization: Sort services based on duration
    for (int i = 0; i < service_count - 1; i++) {
        for (int j = 0; j < service_count - i - 1; j++) {
            if (services[j].duration > services[j + 1].duration) {
                BootService temp = services[j];
                services[j] = services[j + 1];
                services[j + 1] = temp;
            }
        }
    }
    printf("Services optimized based on duration.\n");
}

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("\nBoot optimization interrupted. Cleaning up...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler);
    pthread_mutex_init(&lock, NULL);

    printf("Boot Optimizer Initialization...\n");

    register_service("Networking", 3);
    register_service("Security Check", 5);
    register_service("Boot Disk Check", 2);
    register_service("Load Configuration", 1);
    register_service("Start Main UI", 4);

    display_services();

    optimize_services();

    display_services();

    printf("Starting Boot Process...\n");
    start_boot();

    printf("All services have been booted successfully!\n");

    pthread_mutex_destroy(&lock);
    return 0;
}