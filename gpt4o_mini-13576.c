//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef struct {
    char name[NAME_LENGTH];
    int status; // 0: off, 1: on
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, NAME_LENGTH);
        devices[device_count].status = 0; // Initially off
        device_count++;
        printf("Device '%s' added successfully!\n", name);
    } else {
        printf("Maximum device limit reached! Can't add '%s'.\n", name);
    }
}

void toggle_device(int index) {
    if (index < 0 || index >= device_count) {
        printf("Invalid device index!\n");
        return;
    }
    devices[index].status = !devices[index].status;
    printf("Device '%s' is now %s!\n", devices[index].name, devices[index].status ? "ON" : "OFF");
}

void list_devices() {
    printf("\nCurrent Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" [%d] %s - Status: %s\n", i, devices[i].name, devices[i].status ? "ON" : "OFF");
    }
    printf("\n");
}

void schedule_device(int index, int hour, int minute) {
    if (index < 0 || index >= device_count) {
        printf("Invalid device index!\n");
        return;
    }

    printf("Scheduling device '%s' to turn ON at %02d:%02d...\n", devices[index].name, hour, minute);
    while (1) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);
        if (tm_info->tm_hour == hour && tm_info->tm_min == minute) {
            toggle_device(index);
            break;
        }
        sleep(30); // Check every 30 seconds
    }
}

void command_loop() {
    char command[100];
    while (1) {
        printf("\nSmart Home Automation> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0';  // Strip newline character

        if (strcmp(command, "exit") == 0) {
            printf("Exiting Smart Home Automation... Goodbye!\n");
            break;
        }
        else if (strncmp(command, "add ", 4) == 0) {
            add_device(command + 4);
        }
        else if (strcmp(command, "list") == 0) {
            list_devices();
        }
        else if (strncmp(command, "toggle ", 7) == 0) {
            int index = atoi(command + 7);
            toggle_device(index);
        }
        else if (strncmp(command, "schedule ", 9) == 0) {
            int index, hour, minute;
            sscanf(command + 9, "%d %d %d", &index, &hour, &minute);
            schedule_device(index, hour, minute);
        }
        else {
            printf("Unknown command! Try 'add <device>', 'list', 'toggle <index>', or 'schedule <index> <hour> <minute>'.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");
    command_loop();
    return 0;
}