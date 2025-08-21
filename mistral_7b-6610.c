//MISTRAL-7B DATASET v1.0 Category: Smart home automation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define DEVICE_FILE_PATH "/dev/smart_home_device"

typedef struct {
    char name[20];
    int state;
} Device;

void read_devices(Device devices[], int num_devices) {
    int fd = open(DEVICE_FILE_PATH, O_RDONLY);
    if (fd < 0) {
        perror("Error opening device file");
        exit(EXIT_FAILURE);
    }

    char buffer[1024];
    for (int i = 0; i < num_devices; i++) {
        read(fd, devices[i].name, sizeof(devices[i].name));
        read(fd, &devices[i].state, sizeof(devices[i].state));
    }

    close(fd);
}

void write_devices(Device devices[], int num_devices) {
    int fd = open(DEVICE_FILE_PATH, O_WRONLY);
    if (fd < 0) {
        perror("Error opening device file for writing");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < num_devices; i++) {
        write(fd, devices[i].name, sizeof(devices[i].name));
        write(fd, &devices[i].state, sizeof(devices[i].state));
    }

    close(fd);
}

int main() {
    int num_devices = 2;
    Device devices[num_devices];

    while (1) {
        read_devices(devices, num_devices);

        printf("\nCurrent devices state:\n");
        for (int i = 0; i < num_devices; i++) {
            printf("%s: %s\n", devices[i].name, devices[i].state > 0 ? "On" : "Off");
        }

        printf("\nEnter command (on/off <device_name>): ");
        char command[50];
        scanf("%s", command);

        if (strlen(command) < 5) continue;

        char device_name[20];
        strncpy(device_name, command, 19);
        device_name[19] = '\0';

        int device_index = -1;
        for (int i = 0; i < num_devices; i++) {
            if (strcmp(devices[i].name, device_name) == 0) {
                device_index = i;
                break;
            }
        }

        if (device_index == -1) {
            printf("Unknown device: %s\n", device_name);
            continue;
        }

        devices[device_index].state = devices[device_index].state ? 0 : 1;
        write_devices(devices, num_devices);
    }

    return 0;
}