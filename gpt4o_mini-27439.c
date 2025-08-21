//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>

#define MAX_DEVICES 10
#define BUFFER_SIZE 256

typedef struct {
    char name[20];
    int status; // 0: off, 1: on
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

pthread_mutex_t lock;

void add_device(const char* device_name) {
    pthread_mutex_lock(&lock);
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, device_name, 20);
        devices[device_count].status = 0; // Turned off
        device_count++;
        printf("Device '%s' added successfully!\n", device_name);
    } else {
        printf("Device limit reached! Cannot add '%s'.\n", device_name);
    }
    pthread_mutex_unlock(&lock);
}

void remove_device(const char* device_name) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < device_count; ++i) {
        if (strcmp(devices[i].name, device_name) == 0) {
            devices[i] = devices[device_count - 1]; // Replace with last device
            device_count--;
            printf("Device '%s' removed successfully!\n", device_name);
            pthread_mutex_unlock(&lock);
            return;
        }
    }
    printf("Device '%s' not found!\n", device_name);
    pthread_mutex_unlock(&lock);
}

void toggle_device(const char* device_name) {
    pthread_mutex_lock(&lock);
    for (int i = 0; i < device_count; ++i) {
        if (strcmp(devices[i].name, device_name) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("Device '%s' is now %s!\n", device_name, devices[i].status ? "on" : "off");
            pthread_mutex_unlock(&lock);
            return;
        }
    }
    printf("Device '%s' not found!\n", device_name);
    pthread_mutex_unlock(&lock);
}

void list_devices() {
    pthread_mutex_lock(&lock);
    printf("Registered Devices:\n");
    for (int i = 0; i < device_count; ++i) {
        printf(" - %s: %s\n", devices[i].name, devices[i].status ? "on" : "off");
    }
    pthread_mutex_unlock(&lock);
}

void* command_listener(void* arg) {
    char command[BUFFER_SIZE];
    while (1) {
        printf("Enter command (add/remove/toggle/list/exit): ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "add ", 4) == 0) {
            add_device(command + 4);
        } 
        else if (strncmp(command, "remove ", 7) == 0) {
            remove_device(command + 7);
        } 
        else if (strncmp(command, "toggle ", 7) == 0) {
            toggle_device(command + 7);
        } 
        else if (strcmp(command, "list") == 0) {
            list_devices();
        } 
        else if (strcmp(command, "exit") == 0) {
            break;
        } 
        else {
            printf("Unknown command!\n");
        }
    }
    return NULL;
}

void* automated_task(void* arg) {
    while (1) {
        sleep(10); // Check every 10 seconds
        time_t now = time(NULL);
        struct tm *local = localtime(&now);
        
        if (local->tm_hour == 18 && local->tm_min == 0) {
            toggle_device("Living Room Lights");
        }
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&lock, NULL);
    
    // Adding some default devices
    add_device("Living Room Lights");
    add_device("Bedroom Lights");
    add_device("Kitchen Lights");
    
    pthread_t listener_thread, automation_thread;
    pthread_create(&listener_thread, NULL, command_listener, NULL);
    pthread_create(&automation_thread, NULL, automated_task, NULL);
    
    pthread_join(listener_thread, NULL);
    
    // Cleanup
    pthread_cancel(automation_thread);
    pthread_mutex_destroy(&lock);

    printf("Smart home automation system shutting down...\n");
    return 0;
}