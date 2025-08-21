//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define LOG_FILE "smart_home.log"

typedef struct {
    char name[50];
    int status; // 0 for OFF, 1 for ON
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void log_event(const char* event) {
    FILE* log_fp = fopen(LOG_FILE, "a");
    if (log_fp == NULL) {
        fprintf(stderr, "Yo! Trust no one! Cannot open log file.\n");
        exit(EXIT_FAILURE);
    }
    
    time_t now = time(NULL);
    char* time_str = ctime(&now);
    time_str[strlen(time_str) - 1] = '\0'; // Remove trailing newline

    fprintf(log_fp, "[%s] %s\n", time_str, event);
    fclose(log_fp);
}

void add_device(const char* name) {
    if (device_count >= MAX_DEVICES) {
        printf("Oh no! Too many devices! Cannot add more.\n");
        return;
    }

    strncpy(devices[device_count].name, name, sizeof(devices[device_count].name));
    devices[device_count].status = 0; // Start OFF
    device_count++;

    char log_entry[100];
    sprintf(log_entry, "Device added: %s", name);
    log_event(log_entry);
}

void toggle_device(int index) {
    if (index < 0 || index >= device_count) {
        printf("Suspicious activity detected! Invalid device index.\n");
        return;
    }

    devices[index].status = !devices[index].status;

    char log_entry[100];
    sprintf(log_entry, "Device %s is now %s", devices[index].name, devices[index].status ? "ON" : "OFF");
    log_event(log_entry);
}

void list_devices() {
    printf("Checking for devices...\n");
    
    for (int i = 0; i < device_count; i++) {
        printf("[%d] %s - %s\n", i, devices[i].name, devices[i].status ? "ON" : "OFF");
    }
}

void listen_for_commands() {
    while (1) {
        char command[100];
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            log_event("Exiting program");
            printf("Exiting the paranoid system. Are you sure it's safe?\n");
            break;
        } else if (strncmp(command, "add ", 4) == 0) {
            add_device(command + 4);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            int device_index = atoi(command + 7);
            toggle_device(device_index);
        } else if (strcmp(command, "list") == 0) {
            list_devices();
        } else {
            printf("This command is suspicious! Please repeat.\n");
        }
    }
}

int main() {
    printf("Starting the paranoid smart home automation system...\n");
    listen_for_commands();
    return 0;
}